# Inventario documental de base — T1

Fecha: 7 de diciembre de 2026. Revisión fijada: a4b7d594fcb15f3c8d8ff6f99311c251f1bcf783.

| Elemento | Fuente primaria | Resultado |
|---|---|---|
| Licencia raíz | [LICENSE](https://github.com/RadioFoundry/RadioFoundry/blob/a4b7d594fcb15f3c8d8ff6f99311c251f1bcf783/LICENSE) | MIT; conservar atribución original |
| DM-1701 y FM | [Referencia de radios, tabla inicial](https://github.com/RadioFoundry/RadioFoundry/blob/a4b7d594fcb15f3c8d8ff6f99311c251f1bcf783/docs/user/23-radios.md) | Upstream declara funcionamiento por aire; no reproducido localmente |
| Memorias | [Canales y zonas](https://github.com/RadioFoundry/RadioFoundry/blob/a4b7d594fcb15f3c8d8ff6f99311c251f1bcf783/docs/user/07-channels-zones-vfo.md) | Edición y guardado de canales documentados |
| Menús | [Referencia de radios, tabla de teclas](https://github.com/RadioFoundry/RadioFoundry/blob/a4b7d594fcb15f3c8d8ff6f99311c251f1bcf783/docs/user/23-radios.md) | Menús y controles específicos de DM-1701 documentados |
| CPS | [Programación](https://github.com/RadioFoundry/RadioFoundry/blob/a4b7d594fcb15f3c8d8ff6f99311c251f1bcf783/docs/user/04-programming.md) y [referencia de radios](https://github.com/RadioFoundry/RadioFoundry/blob/a4b7d594fcb15f3c8d8ff6f99311c251f1bcf783/docs/user/23-radios.md) | Editor Codeplug y compatibilidad qdmr por USB declarados |
| Licencias de terceros | [REUSE.toml](https://github.com/RadioFoundry/RadioFoundry/blob/a4b7d594fcb15f3c8d8ff6f99311c251f1bcf783/REUSE.toml) | MIT, BSD-3-Clause y Apache-2.0 entre las anotaciones; no constituye inventario exhaustivo |

No se han encontrado ausencias documentales en FM, memorias, menús o CPS. No se justifica portar módulos de otra base por esa razón. La gestión de claves no forma parte de esta revisión. No se importó ni compiló el firmware, no se verificó el dispositivo propio y no se afirma que sea seguro instalarlo.

## Evidencia del repositorio propio

La [CI de T0](https://github.com/cortes2005franco/DM1701-PRO/actions/runs/47927263583) terminó con éxito. Cubre documentación y pruebas host de interfaz, no RF ni firmware completo.
