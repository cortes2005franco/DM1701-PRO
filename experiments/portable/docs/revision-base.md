# Revisión de base — 7 de diciembre de 2026

- ZIP original recibido: OpenGD77_MDUV380_DM1701_20260130.zip.
- Integridad CRC del ZIP: correcta; 357 entradas.
- SHA-256: 97764b2cfe6ade4e6ecbbadcfa6dc8b62209e391ac0d05748a807b5031354aa9.
- La documentación de origen indica soporte FM/DMR y ausencia del códec AMBE en el código fuente.
- El bloqueo PTT existente es gestionado por software. Su presencia no demuestra que todas las rutas de transmisión estén bloqueadas ni que sea persistente. Requiere validación profesional en hardware.
- La sección de códec vacía utilizada durante la prueba de enlazado no es un códec funcional.
- El código original de terceros no se redistribuye aquí. Su licencia incluye restricciones de uso comercial.
- El flujo de GitHub Actions 47880015489 verificó correctamente un compilador ARM mediante un objeto C aislado; no compiló OpenGD77.
- El módulo propio de preferencias se limita a brillo, apagado de pantalla e idioma. CRC32 detecta corrupción accidental, no autentica datos. No controla memoria física, RF, audio, PTT ni protocolos.
- Alcance: aprendizaje de programación embebida, preferencias de interfaz y prevención de interferencias. No incluye interceptación de comunicaciones privadas, recuperación de claves ni evasión de identificación.
- No existe firmware instalable ni pruebas físicas. No cargar los objetos generados en ningún equipo.
