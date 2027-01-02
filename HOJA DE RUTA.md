# HOJA DE RUTA — PS5 Folder Manager

**Producto:** PS5 Folder Manager  
**Base técnica:** nexHEN v1.50  
**Plataforma:** exclusivamente PS5  
**Rama principal:** `main`  
**Artefacto final previsto:** `PS5FMv0.1.elf`  
**Última revisión:** 2027-01-02

Este documento describe el estado real del repositorio y las decisiones vigentes. No marcar funciones como probadas en consola sin una prueba real. Las ramas de referencia deben conservarse.

## 1. Ramas conservadas

| Rama | Finalidad | Política |
|---|---|---|
| `main` | Rama principal actual de PS5 Folder Manager. Contiene la base nexHEN v1.50 y las integraciones PFM aprobadas. | Desarrollo principal y publicación de cambios. |
| `backup/main-before-nexhen-v1.50-2027-01-02` | Copia íntegra del antiguo `main`, anterior al reemplazo por la importación v1.50. | Solo referencia histórica y recuperación. No modificar. |
| `experiment/nexhen-v1.50-import` | Importación original de nexHEN v1.50 que sirvió como base del nuevo `main`. | Referencia limpia para comparar la base importada. |
| `work/pfm-folder-images-v1.50` | Rama experimental con 15 commits adicionales sobre la importación: imágenes personalizadas, catálogo, selector y presentación en tarjetas. | Conservar intacta como fuente de referencia. Sus cambios PNG se han integrado selectivamente en `main`; no hacer merges automáticos. |

Reglas:
- No eliminar, renombrar ni reutilizar estas ramas sin autorización.
- Comparar siempre los cambios antes de integrar trabajo de una rama de referencia.
- El backup del antiguo `main` debe permanecer intacto.
- La rama `work/pfm-folder-images-v1.50` conserva su estado original; las correcciones nuevas se realizan en `main`.

## 2. Menús OPTIONS — comportamiento objetivo

**Carpeta**
1. Cambiar imagen de la carpeta.
2. Renombrar carpeta.
3. Eliminar carpeta.
4. Ordenar contenido.

**Juego fuera de una carpeta**
1. Añadir a carpeta.

**Juego dentro de una carpeta**
1. Renombrar.
2. Cambiar imagen.
3. Quitar de la carpeta.

«Ordenar contenido» ordena exclusivamente los juegos que contiene esa carpeta. No ordena las carpetas de la biblioteca ni modifica su posición.

La selección de «Ordenar contenido» debe abrir el editor de orden de los juegos de esa carpeta. No debe caer en la pantalla principal de Toolbox por una URI no reconocida. El handler de `FolderOrder` ya se ha añadido al flujo de carpetas; queda validar el recorrido real en PS5.

## 3. Sistema PNG integrado

### Imágenes de carpetas
Prioridad de resolución:
1. `data/PS5 Folder Manager/folders/<nombre_normalizado>.png`
2. `assets/folders/custom/<nombre_normalizado>.png`
3. Composición automática con los iconos de hasta tres primeros juegos de la carpeta.

### Imágenes de juegos
- Imagen personalizada: `data/PS5 Folder Manager/games/<GAMEID>.png`.
- La imagen personalizada sustituye la presentación del icono del juego sin alterar los metadatos originales del título.

### Selector actual
- Fuente única: carpeta interna `data/PS5 Folder Manager/custom/`.
- Presentación simple: lista de PNG seleccionables con su nombre y vista previa del archivo.
- No mostrar contador de imágenes, tamaño, ruta completa ni información técnica redundante.
- Se conserva la acción «Restaurar original».
- No incluir todavía selección USB, páginas web ni cuadrícula 2 × 3.

### Posibles ampliaciones futuras — no implementadas en esta fase
- Explorar imágenes en USB.
- Fuentes web como LaunchBox y SteamGridDB.
- Presentación en cuadrícula de 2 filas × 3 columnas.
Estas ampliaciones quedan aplazadas hasta que se soliciten expresamente.

## 4. Actualizador y control de actualizaciones

- No eliminar referencias generales a `ItsJokerZz/nexHEN` que sigan siendo necesarias para la base técnica.
- El mecanismo de actualización de PS5 Folder Manager debe consultar y descargar exclusivamente desde el repositorio propio:
  `https://github.com/N30RYU/PS5-Folder-Manager`.
- La instalación automática de actualizaciones está deshabilitada en código, incluso si una configuración antigua conserva `debug.auto_update=true`.
- Se permite comprobar si hay una versión nueva y mostrar un aviso; la instalación debe iniciarse manualmente desde Toolbox.
- El diálogo de actualización ofrece «UPDATE» y «CANCEL», sin canal NIGHTLY independiente.
- URL del artefacto de release configurada:
  `https://github.com/N30RYU/PS5-Folder-Manager/releases/latest/download/PS5FMv0.1.elf`.
- El repositorio todavía no tenía releases publicados al realizar esta revisión. El actualizador no podrá descargar una actualización hasta que exista un release con el asset exacto `PS5FMv0.1.elf`.

## 5. Integración realizada en main — 2027-01-02

Se integraron selectivamente los ocho archivos modificados por los 15 commits de `work/pfm-folder-images-v1.50`:
- `folders.h`, `folders.cpp`, `icon.cpp`, `picker.cpp`, `library.js`.
- `page_detours.cpp`, `pages.cpp`, `row_detours.cpp`.

Además:
- Se simplificó el selector PNG a la lista de la carpeta interna, sin contador ni detalles de tamaño/ruta.
- Se añadió la resolución de IDs sintéticos `NEXFxxxxx` para que las acciones de imagen, renombrado, eliminación y ordenación identifiquen la carpeta correcta.
- Se añadió el handler de `FolderOrder` para abrir el editor del contenido de la carpeta.
- Se conectaron L1/R1 con `folder_draft_swap` y la actualización de la lista para mover los juegos dentro de la carpeta; no cambia el orden de las carpetas de la biblioteca.
- Se actualizó el menú OPTIONS en `options.cpp` para ajustarlo a la estructura definida en la sección 2.
- Se cambió el origen del actualizador a los releases de PS5 Folder Manager y se eliminó la instalación automática.
- Las ramas de referencia no se modificaron.

## 6. Compilación obligatoria

Todavía no se ha compilado ni probado esta integración en PS5.

Como se han modificado fuentes de ShellUI y del daemon:
1. Compilar obligatoriamente `shellui.elf`.
2. Compilar obligatoriamente `daemon.elf`.
3. Integrar esos ELF recién compilados dentro del `nexHEN.elf` contenedor.
4. Extraer o inspeccionar el contenedor y verificar que contiene exactamente los ELF recién compilados, comparando sus hashes.
5. Entregar el artefacto final con el nombre exacto `PS5FMv0.1.elf`.

No entregar un contenedor que incluya versiones antiguas de los ELF internos. No compilar PS4. La instalación en consola corresponde al usuario.

## 7. Localización Multi5 — requisito del producto

**Estado: pendiente de implementación; desarrollo incremental autorizado.**

PS5 Folder Manager debe ofrecer una interfaz completamente traducida a cinco idiomas. La localización no se limitará a los menús principales: abarcará todos los textos visibles propios del proyecto, incluidos Toolbox, menús OPTIONS, carpetas y juegos, selector de imágenes, diálogos, notificaciones, mensajes de actualización, ajustes, errores y textos de ayuda.

Idiomas objetivo iniciales:
- Inglés
- Español
- Francés
- Alemán
- Italiano

Criterios técnicos:
- Auditar primero los textos existentes y el mecanismo de idioma disponible en PS5/nexHEN v1.50.
- Centralizar las cadenas traducibles; evitar añadir nuevos textos de interfaz codificados directamente en C++, XML o JavaScript.
- Detectar el idioma del sistema cuando la plataforma lo permita y definir un idioma de reserva coherente.
- Mantener claves estables para cada cadena y separar las traducciones del código funcional.
- Comprobar acentos, caracteres especiales, longitud de cadenas, truncamientos y desbordamientos en pantalla.
- Incorporar la localización progresivamente por módulos, en commits independientes y reversibles.
- No declarar Multi5 completo hasta que se haya auditado la totalidad de los textos visibles y comprobado cada idioma.

La localización se desarrollará en la rama independiente `feature/multi5-localization`; no se mezclará con correcciones funcionales ni se integrará en `main` sin validación.

## 8. Validación pendiente

- [ ] Revisar el diff final de la integración, especialmente los handlers de OPTIONS y las rutas `NEXFxxxxx`.
- [ ] Compilar `shellui.elf` y `daemon.elf`.
- [ ] Integrar ambos en `nexHEN.elf` y verificar hashes internos.
- [ ] Validar en PS5 los cuatro menús OPTIONS y sus acciones.
- [ ] Validar que «Ordenar contenido» ordena los juegos de la carpeta y no las carpetas de la biblioteca.
- [ ] Validar asignación/restauración de PNG de carpeta y juego.
- [ ] Confirmar que no se produce ninguna instalación automática.
- [ ] Publicar un release con el asset exacto `PS5FMv0.1.elf` cuando exista una build aprobada.

---

### 2027-01-02 — Actualización de hoja de ruta
- Se incorpora Multi5 como requisito obligatorio del producto, con implementación incremental en rama independiente.

## Registro

### 2027-01-02
- Se preservó el antiguo `main` en `backup/main-before-nexhen-v1.50-2027-01-02`.
- Se trasladó a `main` el árbol de `experiment/nexhen-v1.50-import`, conservando README y hoja de ruta.
- Se documentaron las ramas permanentes.
- Se integró selectivamente el sistema PNG de `work/pfm-folder-images-v1.50`.
- Se ajustaron los menús OPTIONS, la ruta de ordenación de contenido y el comportamiento del actualizador.
- No se ha iniciado ninguna compilación ni se ha probado la integración en consola.
