# Bloqueos y límites de evidencia

- El repositorio existente no es firmware instalable; véase README.md.
- M0: CI previa de módulos aislados no demuestra compatibilidad del firmware completo. La CI T0 terminó con éxito; los cambios posteriores requieren nueva CI.
- T1: MIT, DM-1701, FM, memorias, menús y CPS documentados por upstream; sin comprobación física propia. La revisión no incluye gestión de claves.
- Licencias por archivo y procedencia de código previo: pendientes de verificación.
- Pruebas físicas, respaldo y restauración: no ejecutadas. No se autoriza grabación.
- No se implementan funciones para recuperar claves ajenas o acceder a comunicaciones privadas sin autorización.

- No se ha importado ni construido RadioFoundry; no existe validación de un firmware integrado.

- T2–T4: no se ha importado el firmware; no hay imagen integrada ni mapa de memoria verificado. No se consideran completados.
- T5 parcial: la prueba de reproducibilidad solo cubre un objeto de preferencias con el mismo compilador; no sustituye las puertas de tamaño o enlace de firmware. Resultados de esta nueva CI pendientes.
