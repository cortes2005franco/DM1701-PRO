# DM1701-PRO — estado de desarrollo

**No es un firmware instalable.** Este repositorio contiene módulos portables de preferencias y pruebas de programación embebida. No controla la radio ni genera imágenes para cargar en ella.

## Resultados verificables

- [Última comprobación integral de los módulos aislados](https://github.com/cortes2005franco/DM1701-PRO/actions/runs/47902369078): navegación, 19 escenarios de temporización, 33 casos de compatibilidad, 343.333 combinaciones de pantalla, 139 casos de configuración y comprobaciones de guardado y recuperación de datos corruptos. Compilación ARM exitosa de los objetos portables, sin generación de firmware.

- [Compilador ARM: comprobación aislada](https://github.com/cortes2005franco/DM1701-PRO/actions/runs/47880015489).
- [Preferencias: 139 pruebas y compilación aislada Cortex-M4](https://github.com/cortes2005franco/DM1701-PRO/actions/runs/47895093724).
- [343.333 combinaciones de pantalla y 139 casos de configuración](https://github.com/cortes2005franco/DM1701-PRO/actions/runs/47895948788).

Estos resultados no demuestran compatibilidad del firmware, funcionamiento de la pantalla física, persistencia real, autonomía ni bloqueo de transmisión.

## Bloqueos

1. Según la revisión técnica registrada, falta una dependencia AMBE del código de origen. Una sección vacía no sustituye un códec funcional.
2. El intento de enlazado original registró errores ARM/Thumb. Su causa no se ha confirmado. Las compilaciones de módulos aislados no resuelven ese error.
3. Las preferencias portables no tienen integración con las estructuras de configuración de OpenGD77.
4. Falta una evaluación cualificada del dispositivo físico y de las protecciones frente a transmisiones accidentales.
5. No existe instalador Windows ni binario de firmware validado.

Para resolver la compatibilidad de la versión original y sus dependencias, corresponde consultar al mantenedor de OpenGD77. No se deben instalar objetos de prueba en el equipo.

## Alcance

Interfaz, preferencias, aprendizaje de programación embebida y seguridad en radioafición autorizada. No incluye interceptación de comunicaciones privadas, recuperación de claves ni evasión de identificación.

- [Revisión de base](docs/revision-base.md)
- [Revisión de interfaz](docs/revision-integracion-interfaz.md)

El repositorio separado de pruebas aritméticas genéricas no es necesario para estas comprobaciones de interfaz. No se requiere repetir estas pruebas para considerar resueltos los bloqueos enumerados.

## Registro de hitos M0–M8

| Hito | Estado |
|---|---|
| M0 | T0: CI host aprobada; T1: revisión documental de FM, memorias, menús, CPS y licencias; M0 abierto |
| M1 | Pendiente |
| M2 | Pendiente |
| M3 | Pendiente |
| M4 | Pendiente |
| M5 | Fuera del alcance de acceso no autorizado |
| M6 | Fuera del alcance de acceso no autorizado |
| M7 | Pendiente de definición autorizada |
| M8 | Pendiente |

Los resultados previos se conservan; no representan cierre de los hitos nuevos. [Bloqueos](BLOCKERS.md) · [Referencia externa](UPSTREAM.md).

- [CI T0 aprobada](https://github.com/cortes2005franco/DM1701-PRO/actions/runs/47927263583).
- [Inventario documental T1](docs/base.md).

- [CI T1 aprobada](https://github.com/cortes2005franco/DM1701-PRO/actions/runs/47928629449).
- T5 parcial (independiente): comprobación de sanitizadores y reproducibilidad de un objeto de preferencias; [CI aprobada](https://github.com/cortes2005franco/DM1701-PRO/actions/runs/47929342437).

- T6 parcial: fuzzing de registros de interfaz con datos sintéticos, [CI aprobada](https://github.com/cortes2005franco/DM1701-PRO/actions/runs/47930194885).
- T12: verificación RF externa pendiente; no requiere UV-9R Plus para avanzar en software.

- T6 ampliado: validación de longitud exacta de registros de preferencias, 70 comprobaciones previstas y fuzzing de entradas cortas. [CI aprobada](https://github.com/cortes2005franco/DM1701-PRO/actions/runs/47931021007).
- Avance según los criterios originales: M0 abierto; 0 de 9 hitos cerrados. No hay firmware integrado. Los resultados host no equivalen a progreso de integración o validación RF.

- Optimización CI de módulos portables: host y fuzzing en paralelo, puerta conjunta y registros descargables. Sin integración de firmware ni avance de recepción RF; [CI aprobada](https://github.com/cortes2005franco/DM1701-PRO/actions/runs/47932072239).

- [T2: evaluación de integración y decisión](docs/integracion.md). No se ha importado ni compilado firmware. El alcance original no se puede completar mediante esta revisión.
