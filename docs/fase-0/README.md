# Fase 0 · enlace DM-1701

Base d694ec823c020412685e64a3675eb5e8571f9879. El mapa adjunto corresponde al enlace local de las fuentes de este paso con el identificador de esa base y GNU Arm 14.2.Rel1. Cada ejecución del job DM-1701 archiva el mapa del commit que ejecutó, el script y el informe con ambos SHA-256. El firmware de esta fase conserva las funciones del fork, incluidas las de transmisión. Es una prueba de enlace sin conexión a hardware.

| Sección | Dirección de carga | Bytes |
|---|---:|---:|
| .data | 0x0805A4A0 | 12.892 |
| .ccmram | 0x0805D6FC | 46.736 |
| Fin exclusivo antes del códec | 0x08068D8C | |
| Reserva AMBE | 0x0807537C | 297.904 |
| Holgura posterior | 0x080BDF2C | 8.404 |

El ELF deja 50.672 bytes antes de la ranura. La SRAM ocupa 119.768 bytes hasta el fin de la reserva de heap y pila, incluida la alineación entre secciones. Quedan 11.304 bytes de espacio estático. En CCM quedan 18.800 bytes. El desglose de los 55.440 bytes originales está en [ccm.tsv](ccm.tsv). La lista de últimas llamadas y el búfer de sector SPI pasan a .bss ordinaria, que el arranque inicializa. Juntos liberan 8.704 bytes de CCM. El mayor búfer restante, el de notificaciones, requiere 25.600 bytes y excede la SRAM libre. No se midió el consumo dinámico de pila en la radio.

La comprobación recorre las direcciones de carga del ELF, exige la reserva exacta y prueba el cargador con el donante oficial validado por SHA-256. Un transporte en memoria intercepta todas las operaciones de USB. La imagen fusionada ocupa 728.876 bytes y los bloques de transporte ocupan 729.088 bytes tras el relleno. Solo se archivan metadatos, log, mapa y script.

**Hallazgo para el futuro ensayo de recuperación.** El cargador de esta base llama a page_erase para todas las entradas de su tabla, incluidas 0x080C0000, 0x080E0000 y 0x08100000. El ensayo interceptó estas llamadas. Limitar el tamaño de la imagen no limita las direcciones de borrado de ese cargador. Este paso no valida el procedimiento de grabación.
