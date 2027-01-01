#pragma once
#include <condition_variable>
#include <cstdint>
#include <functional>
#include <mutex>
#include <optional>
#include <stop_token>
#include <thread>
#include <utility>

namespace dj::app
{
// One worker thread that keeps only the latest job. Submitting or cancelling stops the job in
// progress and discards its result. The owner thread submits, cancels and takes.
// Result must be default constructible.
template <typename Result> class LatestJob final
{
  public:
    using Work = std::function<Result(std::stop_token)>;

    LatestJob() = default;
    ~LatestJob() { cancel(); }
    LatestJob(const LatestJob &) = delete;
    auto operator=(const LatestJob &) -> LatestJob & = delete;

    void submit(Work work)
    {
        {
            const std::scoped_lock lock(mutex);
            replace();
            next = std::move(work);
            active = true;
        }
        ready.notify_one();
    }

    void cancel()
    {
        const std::scoped_lock lock(mutex);
        replace();
        active = false;
    }

    [[nodiscard]] auto busy() const -> bool
    {
        const std::scoped_lock lock(mutex);
        return active;
    }

    auto take() -> std::optional<Result>
    {
        const std::scoped_lock lock(mutex);
        if (!finished)
            return std::nullopt;
        finished = false;
        return std::optional<Result>{std::move(result)};
    }

  private:
    void replace()
    {
        current.request_stop();
        current = std::stop_source{};
        next.reset();
        finished = false;
        ++generation;
    }

    void run(std::stop_token stop)
    {
        std::unique_lock lock(mutex);
        while (ready.wait(lock, stop, [this] { return next.has_value(); }))
        {
            const auto work = std::exchange(next, std::nullopt);
            const auto ticket = generation;
            const auto token = current.get_token();
            lock.unlock();
            auto value = (*work)(token);
            lock.lock();
            if (ticket != generation || stop.stop_requested())
                continue;
            result = std::move(value);
            finished = true;
            active = false;
        }
    }

    mutable std::mutex mutex;
    std::condition_variable_any ready;
    std::stop_source current;
    std::optional<Work> next;
    Result result{};
    std::uint64_t generation{};
    bool active{}, finished{};
    std::jthread worker{[this](std::stop_token stop) { run(stop); }};
};
} // namespace dj::app
