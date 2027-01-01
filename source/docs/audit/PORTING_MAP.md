# Porting Map — PS5 Folder Manager

## 1. Objetivo de la adaptación

Extraer el sistema de carpetas virtuales de nexHEN y convertirlo en un
proyecto independiente. Reutilizar la implementación existente siempre
que sea posible, aislando las dependencias de nexHEN y eliminando las
funcionalidades que no pertenecen al gestor.

El repositorio original no se modifica.

## 2. Componentes

### Bootstrapper
Origen de referencia:
- source/bootstrapper/source/main.cpp
- source/common/source/payload_spawn.cpp

Reutilización prevista:
- Despliegue de ELF y recursos.
- Inicio del supervisor.
- Mecanismo de ejecución de payloads, si resulta necesario.

No portar el bootstrapper completo ni sus servicios ajenos al proyecto.

### Supervisor
Origen de referencia:
- source/daemon/source/main.cpp
- source/common/source/process.cpp
- source/common/source/platform.cpp
- assets/deps/NineS

Reutilización prevista:
- Detección de SceShellUI.
- Comprobación de estabilidad e identidad del proceso.
- Inyección y control de duplicados.
- Detección de reinicios y reintentos.
- Registro del estado del worker.

NineS es una biblioteca de inyección, no un supervisor.
Su código depende de lib-ptrace y elfldr.

El supervisor deberá ser independiente del daemon completo de nexHEN.

### Folder Manager
Origen de referencia:
- source/shellui/folders/
- source/shellui/source/scripts.cpp
- source/shellui/source/detours.cpp

Reutilización prevista:
- Gestión y persistencia de carpetas.
- Selector y editor de juegos.
- Generador original de iconos.
- Integración con los módulos internos de ShellUI.
- Sincronización de datos entre C++ y JavaScript.

## 3. Código de carpetas

### folders.cpp
Reutilizar la lógica de:
- Lectura y escritura de carpetas.
- Validación de Title IDs y nombres.
- Creación, renombrado y eliminación.
- Detección de juegos instalados.
- Edición y orden de juegos.
- Sincronización de cambios.

Adaptar:
- Exclusividad actual de pertenencia.
- Eliminación global de títulos.
- Identificación de carpetas por nombre.
- Dependencias de UI, IPC, logging y estado de nexHEN.

### picker.cpp
Reutilizar la lógica de:
- Obtención del nombre original.
- Obtención de iconos appmeta.
- Construcción de listas y selección múltiple.

Aislar las utilidades XML y la integración con la interfaz de nexHEN.

### icon.cpp
Preservar el generador original:
- Mosaico de hasta tres carátulas.
- Búsqueda de fuentes de iconos.
- Caché basada en las fuentes.
- Decodificación y codificación PNG.
- Icono personalizado como sustitución visual.
- Recuperación del icono generado al restablecer.

Aislar rutas, logging, lectura de archivos y recursos de nexHEN.
No sustituir el generador por una implementación nueva.

## 4. JavaScript y ShellUI

### home.js
Reutilizar el mecanismo de transformación de listas y creación de tiles
virtuales.

Adaptar:
- Pertenencia múltiple.
- Identificación estable de carpetas.
- Personalización por relación carpeta-juego.
- Distribución y límites de filas.

Descartar las funciones generales de ocultación, etiquetas, trazas y
personalización global de nexHEN.

### library.js
Reutilizar los interceptores que permiten presentar filas virtuales
en Biblioteca.

Adaptar:
- Filtrado de juegos por carpeta.
- Orden manual.
- Identificación de la carpeta activa.
- Nombre e icono propios de cada relación juego-carpeta.

No portar las modificaciones generales de pestañas, búsqueda, botones,
cierre de aplicaciones ni etiquetas de nexHEN.

### core.js y capture.js
Investigar y aislar únicamente el mecanismo necesario para acceder a
los módulos internos de ShellUI e interceptar sus cargas.

No incorporar inicialmente las herramientas de diagnóstico y tracing.

### names.js
No reutilizar. Su modificación global de nombres contradice el modelo
de personalización independiente por carpeta.

## 5. Integración Mono y JavaScript

Referencia:
- source/shellui/source/scripts.cpp
- source/shellui/source/detours.cpp

Investigar y aislar:
- Localización del executor React Native.
- Hook de RunScript.
- Evaluación de JavaScript mediante Mono.
- Seguimiento de instancias Home y Library.
- Gestión segura de GC handles.
- Sincronización de datos y estados.

ConsoleLog y el sistema actual de mensajes deben evaluarse antes de
conservarlos.

No portar el sistema completo de detours de nexHEN.

## 6. Dependencias técnicas

### NineS
Archivos fuente identificados:
- inject.cpp
- log.cpp
- plugin.cpp
- proc.cpp
- remote.cpp
- ucred.cpp

El Makefile de NineS compila sus fuentes como biblioteca estática.
El proyecto nexHEN integra esas fuentes en common.

Dependencias:
- lib-ptrace.
- elfldr.
- Headers del PS5 Payload SDK.

Evaluar el conjunto mínimo necesario para inyectar Folder Manager.
No copiar plugin.cpp si no se necesita la funcionalidad de plugins.

### Hooks
Referencia:
- source/common/source/hooks.cpp

Aislar únicamente las funciones necesarias para los hooks de ShellUI.
Revisar el registro persistente, la restauración y la propiedad de cada
hook antes de reutilizarlo.

## 7. Modelo de datos obligatorio

La personalización individual se almacena dentro de cada entrada de
juego en folders.json.

Cada entrada se identifica por Title ID y puede contener:
- Nombre personalizado.
- Icono personalizado.
- Posición dentro de la carpeta.

No se utilizará games.json como registro global de overrides.

Un mismo juego puede estar en varias carpetas y tener una configuración
independiente en cada una.

## 8. Funcionalidades que no se portarán inicialmente

- Gestión de plugins.
- Servidores y servicios de nexHEN.
- Menús generales de nexHEN.
- Renombrado global de juegos.
- Ocultación de contenido PSN.
- Gestión de playtime y versiones.
- Overlays y notificaciones generales.
- Funciones de diagnóstico no necesarias.
- Modificaciones generales de pestañas y botones de ShellUI.

## 9. Requisitos pendientes de verificación

- Arranque independiente del supervisor.
- Compatibilidad del ELF con el mecanismo de carga elegido.
- Compatibilidad entre versiones de firmware.
- Inicialización Mono fuera del flujo completo de nexHEN.
- Dependencias exactas de los interceptores Home y Library.
- Persistencia y migración del formato de carpetas.
- Comportamiento con pertenencia múltiple.
- Límites reales de ShellUI al modificar el número de juegos por fila.
- Recuperación segura ante reinicios o fallos de ShellUI.

## 10. Estado

Mapa de reutilización documentado.
No se ha copiado código ni se han modificado archivos del repositorio
original.
