# T2 — evaluación de integración y decisión

Fecha: 2026-12-07. Referencia: a4b7d594fcb15f3c8d8ff6f99311c251f1bcf783.

| Aspecto | Resultado | Evidencia |
|---|---|---|
| Interfaz | Upstream documenta simulación de pantallas sin radio física; separación reutilizable no demostrada en nuestro árbol | [Guía de pruebas](https://github.com/RadioFoundry/RadioFoundry/blob/a4b7d594fcb15f3c8d8ff6f99311c251f1bcf783/docs/dev/testing.md) |
| Licencias | Se deben conservar avisos, autores, contribuyentes y licencias de terceros cuando corresponda | [FORKING](https://github.com/RadioFoundry/RadioFoundry/blob/a4b7d594fcb15f3c8d8ff6f99311c251f1bcf783/FORKING.md), [REUSE](https://github.com/RadioFoundry/RadioFoundry/blob/a4b7d594fcb15f3c8d8ff6f99311c251f1bcf783/REUSE.toml) |
| Códec | El códec propietario no está incluido en la licencia del código base | [FORKING, límites de licencia](https://github.com/RadioFoundry/RadioFoundry/blob/a4b7d594fcb15f3c8d8ff6f99311c251f1bcf783/FORKING.md) |
| CI propia | Seis ejecuciones aprobadas; la última valida host, fuzz y puerta conjunta | [CI](https://github.com/cortes2005franco/DM1701-PRO/actions/runs/47932072239) |
| Integración real | No realizada; no hay firmware ni validación física | Árbol propio |

## Decisión

La revisión T2 es documental, no un portado. Se conservan los módulos existentes y no se añaden dependencias RF. El proyecto original incluye recuperación de claves sin autorización y no se integra una base que facilite ese objetivo. El alcance viable independiente es una interfaz/simulador de escritorio, configuración local y análisis de datos sintéticos o autorizados. No se afirma compatibilidad de binario ni ausencia de emisión.

No repetir las pruebas existentes como sustituto de un avance real de firmware. La revisión no cierra M0.
