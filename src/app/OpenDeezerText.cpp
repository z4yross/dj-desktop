#include "app/OpenDeezerText.h"

#include "app/Text.h"

namespace dj::app
{
using opendeezer::Failure;

auto openDeezerIssue(Failure failure) -> juce::String
{
    switch (failure)
    {
    case Failure::none:
        return {};
    case Failure::invalidAddress:
        return tr("Dirección no válida. Usa http://127.0.0.1:7655 o el puerto que indique "
                  "OpenDeezer.");
    case Failure::tokenMissing:
        return tr("Falta el token. Créalo en OpenDeezer y pégalo en Conexión.");
    case Failure::unreachable:
        return tr("OpenDeezer no responde. Ábrelo en este equipo y revisa la dirección.");
    case Failure::tokenRefused:
        return tr("OpenDeezer rechazó el token. Crea una conexión nueva y pega su token.");
    case Failure::scopeMissing:
        return tr("Al token le faltan permisos. Créalo con búsqueda y audio (library y stream).");
    case Failure::notLoggedIn:
        return tr("OpenDeezer no tiene sesión de Deezer. Inicia sesión en OpenDeezer.");
    case Failure::busy:
        return tr("OpenDeezer está ocupado. Espera unos segundos y vuelve a intentarlo.");
    case Failure::trackUnavailable:
        return tr("Pista no disponible para esta cuenta o país.");
    case Failure::previewOnly:
        return tr("La cuenta solo recibe un avance de 30 segundos. No se cargó la pista.");
    case Failure::unsupportedFormat:
        return tr("OpenDeezer entregó un formato que los decks no leen. No se cargó la pista.");
    case Failure::tooLarge:
        return tr("La pista supera el tamaño admitido.");
    case Failure::interrupted:
        return tr("La descarga se interrumpió. Vuelve a intentarlo.");
    case Failure::storage:
        return tr("No se pudo guardar la descarga. Revisa el espacio en disco.");
    case Failure::cancelled:
        return tr("Descarga cancelada.");
    case Failure::unexpected:
        break;
    }
    return tr("Respuesta inesperada. Comprueba que tu OpenDeezer incluye la API para apps de DJ.");
}
} // namespace dj::app
