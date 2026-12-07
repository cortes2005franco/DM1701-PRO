# Requisitos de interfaz y validación — 2026-12-07

Estado: especificación, no implementación ni prueba física.

## Interfaz
- Español, menús claros y preferencias persistentes.
- Brillo diurno y nocturno ajustable.
- Retroiluminación con temporizador seleccionable de 5, 15 o 30 segundos; opción sin vencimiento.
- Reactivación de pantalla con interacción de botones, ajuste de volumen (si el hardware permite detectar el evento) y actividad de recepción autorizada.
- Mostrar banda, modo y estado de seguridad de un canal propio configurado; indicadores de código de color y ranura para casos DMR de laboratorio autorizados. No presentar datos no confirmados como detectados.
- Estado de audio no disponible cuando no exista compatibilidad o autorización.

## Validación
- Evaluar la latencia de audio en señales propias de laboratorio, sin prometer recepción íntegra desde el inicio de cada llamada.
- Lista de canales autorizados y evaluación de alternancia de canales preconfigurados; no se presume recepción simultánea real.
- Conservar preferencias de interfaz y comprobar recuperación ante datos corruptos.
- Mantener protecciones contra transmisiones accidentales; cualquier prueba física requiere supervisión cualificada.
- No implementar búsqueda indiscriminada de comunicaciones ajenas, recuperación de claves, evasión de identificación ni ampliación de rangos RF.

## Límites
Los resultados de módulos portables no demuestran que los controles estén conectados al hardware. AMBE, enlazado original, integración y validación física siguen pendientes. No se dispone de firmware instalable.
