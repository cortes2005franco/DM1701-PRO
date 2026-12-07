# Revisión de integración de interfaz — 2026-12-07

Fuente examinada: ZIP OpenGD77_MDUV380_DM1701_20260130.zip recibido del usuario. Revisión estática, sin conectar ni modificar el dispositivo.

## Hallazgos

| Preferencia | Módulo propio | OpenGD77 original |
|---|---|---|
| Brillo activo | 0–100 % | 1–100 % en el menú; niveles distintos para día y noche |
| Temporizador | 5–120 s | Menú con máximo de 30 s, pasos de 5 s; 0 significa sin vencimiento; el tipo subyacente permite 0–255 |
| Idioma | Booleano español | Selección de idioma secundario, dependiente de la variante compilada |
| Persistencia | Registro portable de 16 bytes con CRC | Estructura y rutina de persistencia propias |

Archivos revisados en el ZIP:
- application/include/functions/settings.h (líneas 224–228)
- application/source/functions/settings.c (líneas 186–196, 284–307, 624–634)
- application/source/user_interface/menuDisplayOptions.c (líneas 52–64, 587–594, 744–751, 984–992, 1044–1083)
- application/include/io/display.h (línea 35)
- application/source/user_interface/menuLanguage.c (líneas 296–325)
- application/include/user_interface/languages/spanish.h (línea 50)
- README.md y application/source/linkerdata/readme.txt

## Decisión

No sustituir la estructura nativa por el registro portable: no son compatibles. No se ha aplicado ningún parche al firmware. Las pruebas del módulo portable no acreditan persistencia de datos, seguridad de transmisión ni funcionamiento en hardware. La presencia de una traducción española tampoco acredita que esté incluida en cualquier compilación.

El ZIP original no contiene AMBE; la documentación del fabricante del firmware describe esta dependencia y la sección vacía solo sirve para el enlazado de prueba. La compilación local registrada falla en el enlace ARM/Thumb. El éxito de Clang para el módulo aislado no resuelve dicho error del proyecto original.

## Criterios antes de considerar una integración de interfaz

- Mantener intactas las preferencias ajenas a la pantalla y al idioma.
- No alterar rangos RF, funciones de transmisión ni controles de acceso.
- Comprobar límites, conservación de configuración y funcionamiento de los menús.
- No distribuir imágenes de firmware sin una compilación reproducible y una revisión física cualificada.
- Limitar las actividades a programación embebida y radioafición autorizada; no desarrollar interceptación privada ni evasión de identificación.

Resultado de CI anterior: ejecución 47895093724, ambos trabajos exitosos. No se generó ni instaló firmware.
