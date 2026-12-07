# Pruebas host

Ejecutar desde la raíz: `bash host/check-portable.sh`.

El script compila y ejecuta los tres programas de prueba existentes con ASan y UBSan, detección de fugas y advertencias como errores. Después compila dos copias independientes de settings.c con -Os, compara bytes y SHA-256. Se limpia el directorio temporal incluso si falla una prueba.

Esto comprueba un objeto portable con el mismo compilador, no reproducibilidad cruzada, firmware, AMBE, radio ni memoria física. Las pruebas originales permanecen en tests/.

## Fuzzing de preferencias

`bash host/fuzz-preferences.sh` usa clang/libFuzzer, ASan y UBSan con 100.000 ejecuciones previstas y cuatro semillas sintéticas. Comprueba codificación, decodificación, valores predeterminados ante corrupción y roundtrip. No procesa señales de radio ni claves. La cifra real y resultados se consultan en CI.

Las funciones decode_sized exigen longitud exacta antes de leer bytes. Las pruebas de longitudes verifican registros de 0 a 32 bytes y punteros nulos. El fuzzing ya no descarta entradas cortas.

## Ejecución paralela

CI ejecuta las pruebas host y el fuzzing en trabajos independientes; la puerta conjunta exige éxito de ambos. Se elimina la ejecución duplicada de tres pruebas que ya cubre check-portable.sh con ASan y UBSan. Los registros se guardan como artefactos durante 14 días, incluso si un paso de pruebas falla. Los runs obsoletos de la misma referencia se cancelan. No se ha medido aún el ahorro de tiempo.
