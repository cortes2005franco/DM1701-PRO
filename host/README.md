# Pruebas host

Ejecutar desde la raíz: `bash host/check-portable.sh`.

El script compila y ejecuta los tres programas de prueba existentes con ASan y UBSan, detección de fugas y advertencias como errores. Después compila dos copias independientes de settings.c con -Os, compara bytes y SHA-256. Se limpia el directorio temporal incluso si falla una prueba.

Esto comprueba un objeto portable con el mismo compilador, no reproducibilidad cruzada, firmware, AMBE, radio ni memoria física. Las pruebas originales permanecen en tests/.
