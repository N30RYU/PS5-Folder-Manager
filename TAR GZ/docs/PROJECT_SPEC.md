# PS5 Folder Manager

**PS5 Folder Manager** by N30RYU

## 1. Objetivo

Crear un ELF independiente para gestionar bibliotecas virtuales de juegos
en PS5, sin depender de nexHEN en tiempo de ejecución.

Las carpetas son colecciones virtuales de Title IDs. No crean directorios
físicos, no mueven juegos y no modifican las bases de datos del sistema.

## 2. Arquitectura

### Bootstrapper
- Iniciar el supervisor.
- Preparar y desplegar los recursos necesarios.
- Gestionar la carga inicial del supervisor.

### Supervisor
- Detectar el proceso SceShellUI.
- Esperar a que ShellUI esté estabilizado.
- Inyectar Folder Manager.
- Evitar inyecciones duplicadas.
- Detectar reinicios de ShellUI y volver a inyectar cuando corresponda.

### Folder Manager
- Integrarse con ShellUI.
- Mostrar carpetas virtuales en Home y Biblioteca.
- Gestionar nombres, iconos, juegos y orden.
- Persistir los datos entre reinicios.

## 3. Datos y comportamiento

- Las carpetas contienen Title IDs.
- Un juego puede pertenecer a varias carpetas.
- No se permiten duplicados dentro de una misma carpeta.
- Cada relación carpeta-juego puede tener nombre e icono propios.
- Los cambios individuales no afectan al juego original ni a otras carpetas.
- Al quitar un juego, desaparecen sus personalizaciones de esa relación.
- Mover un juego conserva sus personalizaciones.
- Añadirlo mediante una operación normal comienza con sus datos originales.
- El orden manual debe persistir.

## 4. Iconos

Se conservará el generador original de nexHEN.

- Generación automática mediante mosaico de carátulas.
- Reutilización de la caché cuando las fuentes no cambien.
- Icono PNG personalizado como sustitución visual.
- Restablecer el icono recupera el mosaico generado.
- Investigar y aislar las dependencias originales del generador.

## 5. Interfaz

### Opciones de juego fuera de una carpeta
- Añadir a carpeta…

### Opciones de carpeta
- Cambiar nombre.
- Cambiar icono.
- Editar juegos.
- Eliminar carpeta.

### Edición individual dentro de una carpeta
- Ordenar juego.
- Mover a otra carpeta.
- Cambiar nombre.
- Cambiar icono.
- Restablecer valores predeterminados.

Los juegos dentro de las carpetas conservarán las opciones normales de
ejecución y eliminación de PS5.

## 6. Configuración futura

Incluir una opción para elegir cuántos juegos aparecen por fila en Home.
Debe afectar también a la distribución de las carpetas virtuales y
respetar los límites de ShellUI.

Se investigarán las rutinas originales homeTileLimit, fitRow y widenLoader.

## 7. Notificación de carga

Al iniciarse, mostrar:

PS5 Folder Manager
by N30RYU

La notificación será propia del proyecto y no dependerá de la bienvenida
de nexHEN.

## 8. Restricciones

- No modificar app.db, appinfo.db ni otras bases de datos del sistema.
- No alterar Title IDs ni instalaciones.
- No mover ni duplicar juegos.
- No modificar el repositorio original de nexHEN.
- No incorporar funciones ajenas a la gestión de carpetas.
- Reutilizar código existente cuando sea técnicamente viable.
- Verificar las dependencias antes de copiar o adaptar código.
- Mantener separados bootstrapper, supervisor y Folder Manager.

## 9. Estado

Estructura inicial creada.

Auditoría de nexHEN completada a nivel de análisis. La integración
independiente, el arranque, la compatibilidad de firmware y la compilación
todavía deben implementarse y verificarse.

No considerar ninguna de estas capacidades como probada hasta realizar
pruebas en PS5.
