# HOJA DE RUTA — PS5 Folder Manager

**Proyecto:** PS5 Folder Manager beta1  
**Plataforma objetivo:** exclusivamente PS5  
**Rama de trabajo:** `work/pfm-folder-manager-full-source-2027-01-01`  
**Última revisión registrada:** 2027-01-02  
**Estado de compilación:** objetivo único: compilar la configuración/target PS5 de nexHEN como `PS5 Folder Manager.elf`, una vez completadas todas las funciones. No volver a compilar la ELF de PS4.

Este documento es la referencia persistente del trabajo. Antes de continuar una sesión, consultar esta hoja y verificar el HEAD real de la rama. Después de cada cambio relevante, actualizar el estado, los riesgos y el último commit. No marcar una tarea como terminada sin evidencia en código; no afirmar que algo funciona en consola sin prueba real.

## 0. Prioridades y metodología de trabajo — 2027-01-02

### Prioridad 1 — nexHEN 1.50 sin auto-update y conservar el acceso original de «Ordenar contenido»

- Mantener nexHEN limitado a la versión **1.50** y bloquear las actualizaciones automáticas y manuales.
- Auditar todos los mecanismos que puedan actualizar nexHEN: comprobaciones, avisos, descargas, instaladores y acciones manuales.
- Rechazar versiones superiores a 1.50 antes de descargar, sustituir o instalar componentes.
- No degradar automáticamente una instalación que actualmente pueda estar en 2.0. Cualquier restauración a 1.50 será una operación separada y requerirá autorización expresa.
- **Conservar «Ordenar contenido» en el menú contextual de carpeta que aparece al pulsar OPTIONS sobre una carpeta**, exactamente en su ubicación original.
- En esta prioridad se conserva también su recorrido original: al seleccionar «Ordenar contenido», redirige a Toolbox. No se corrige todavía el fallo de ese recorrido; eso corresponde exclusivamente a la Prioridad 2.
- «Ordenar contenido» **no es una opción dentro de Toolbox** ni un acceso independiente en otro menú.
- Criterio de aceptación: bloqueo de actualizaciones verificado en código y prueba en PS5; opción contextual OPTIONS conservada en su ubicación original y redirección original preservada. No declarar probado lo que no se haya probado.

### Prioridad 2 — arreglar «Ordenar contenido»

- Corregir el recorrido de «Ordenar contenido» invocado desde OPTIONS sobre una carpeta.
- Mantener la opción en ese menú contextual; no trasladarla al interior de Toolbox ni convertirla en un acceso independiente.
- Investigar y corregir el fallo que provoca que la redirección original a Toolbox no funcione correctamente.
- Criterio de aceptación: seleccionar OPTIONS sobre una carpeta, elegir «Ordenar contenido» y completar el flujo previsto sin bloqueo ni cierre inesperado; verificarlo en PS5.

### Prioridad 3 — dejar terminado el selector y la gestión USB

- Completar la detección y selección de imágenes desde unidades USB, incluyendo rutas `/mnt/usb0` a `/mnt/usb7`, navegación con mando, miniaturas, nombres, selección y manejo de errores.
- Verificar montaje/desmontaje, unidades múltiples, directorios vacíos, archivos no compatibles, rutas inválidas y desconexión de una unidad mientras el selector está abierto.
- Mantener una cuadrícula de **2 filas × 3 columnas** (seis imágenes), miniaturas sin deformación ni recorte y sin contador global.
- No mezclar este trabajo con cambios de menús, integración de red, Toolbox ni otras funciones.
- Criterio de aceptación: revisión del código, compilación de la fase y pruebas específicas en PS5.

### Prioridad 4 — ocultar Toolbox

- Abordar el ocultamiento de Toolbox como una fase independiente, después de completar las prioridades anteriores.
- Respetar la ubicación contextual de «Ordenar contenido» en OPTIONS sobre una carpeta y el comportamiento definido en las prioridades 1 y 2.
- No eliminar implementaciones ni handlers que deban seguir disponibles para el flujo de gestión de carpetas.
- Definir y verificar qué accesos de Toolbox se ocultan y cuáles deben permanecer por dependencia funcional; no romper la redirección de «Ordenar contenido».
- Criterio de aceptación: auditoría de entradas, IDs, rutas y handlers, seguida de prueba de navegación en PS5.

### Prioridad 5 — pestañas web en el selector PNG y búsquedas por nombre

- Añadir al selector PNG pestañas para las dos fuentes web: **LaunchBox** y **SteamGridDB**.
- Mantener la misma cuadrícula de **2 filas × 3 columnas** (seis imágenes visibles), coherente con el selector local/USB: miniaturas sin deformación ni recorte, navegación con mando, nombres y selección manual.
- Para cada juego, ejecutar hasta seis búsquedas:
  1. Tres búsquedas basadas en el **nombre completo del juego**.
  2. Tres búsquedas basadas en las **dos palabras más largas del nombre del juego**.
- Aplicar la lógica de búsqueda a ambas fuentes, deduplicar resultados y priorizar imágenes pertinentes. No inventar resultados ni rellenar huecos artificialmente.
- Mostrar la procedencia y el título asociado cuando estén disponibles; permitir elegir manualmente la imagen.
- Mantener las credenciales de SteamGridDB fuera de URLs, query strings y logs; usar el mecanismo seguro de configuración que se defina al implementar esta fase.
- Criterio de aceptación: pruebas de consultas, relevancia, deduplicación, navegación y selección en ambas pestañas, además de validación en PS5.

### Metodología obligatoria — una fase cada vez

- Trabajar estrictamente en este orden: **Prioridad 1 → Prioridad 2 → Prioridad 3 → Prioridad 4 → Prioridad 5**.
- No implementar varias prioridades en un mismo cambio o commit. Cada fase tendrá sus propios cambios, revisión, commit y validación.
- Tras cada fase, actualizar esta hoja con archivos afectados, pruebas, resultado y SHA del commit.
- Si una fase falla, corregirla dentro de esa misma fase; no avanzar ni introducir cambios de otras fases para intentar solucionarla.
- No iniciar una compilación global final hasta completar las funciones previstas. Las compilaciones intermedias solo se harán si forman parte del flujo autorizado de GitHub Actions y sirven para validar de forma aislada la fase actual.
- No instalar ni modificar la consola del usuario sin autorización expresa.

## 1. Reglas de trabajo no negociables

- Las ramas `backup/main-before-nexhen-v1.50-2027-01-02`, `experiment/nexhen-v1.50-import` y `work/pfm-folder-images-v1.50` se conservan como referencias permanentes del proyecto; no eliminarlas ni reutilizarlas para otros fines. `main` es la rama principal actual. Las ramas de referencia no se integran automáticamente: comparar sus cambios con `main` y decidir cada integración por separado. Antes de modificar archivos originales de `main`, conservar un backup verificable. La hoja de ruta se mantiene en `main` como referencia.
- No tocar la instalación local del usuario, bases de datos Sony ni datos de usuario.
- No compilar la ELF de PS4: esa build se descarta y no se volverá a generar. La única compilación prevista es el target/branch PS5 de nexHEN; el archivo de salida debe llamarse exactamente `PS5 Folder Manager.elf`. No iniciar la compilación hasta completar todas las funciones previstas. El usuario ha especificado y autorizado el objetivo/nombre de salida; la condición de finalización funcional sigue vigente. No instalar sin autorización expresa.
- No modificar `pfm_video.cpp`, LiveShell ni código/repositorios PS3.
- No borrar archivos ajenos o untracked.
- Prioridad PS5; la build PS4 se puede descartar.
- Preservar la arquitectura y funciones originales de nexHEN. Ocultar de la interfaz lo que no corresponda, sin eliminar implementaciones ni handlers.
- Mantener la navegación, IDs, diálogos, teclado, botones, iconos, refresco, persistencia y localización nativos.
- Toda etiqueta visible nueva o conservada debe estar localizada en Multi5: inglés, español, alemán, italiano y francés.
- No declarar una compilación correcta sin compilar. No declarar una función probada sin probarla en PS5.
- No exponer claves API en URL, QR, logs ni IPC.

## 2. Estado actual verificado

### Repositorio y rama

- Rama activa: `work/pfm-folder-manager-full-source-2027-01-01`
- HEAD verificado al crear esta hoja: `c0846bdd8577e627b1a04ae0f681407a4fb30e25`
- Commit anterior: `Keep folder content sorting out of Toolbox`
- `main` se mantiene como rama de referencia/publicación; el desarrollo continúa en la rama de trabajo. La primera publicación de esta hoja en `main` se realiza el 2027-01-02. El archivo no existía previamente en `main`, por lo que no había un original que respaldar.
- La rama contiene el árbol fuente nexHEN importado y los cambios de integración descritos abajo.

### Cambios ya registrados en la rama

1. **Ordenación de contenido de carpetas** — commit `24cdcb44bf562733f0b74a4b6317e718bce11140`
   - Añadido flujo para ordenar los juegos de una carpeta mediante el mecanismo de ordenación existente.
   - Se añadió el XML `folder_content_sort_<slot>.xml` y la entrada `folder_draft_begin_content(slot)`.
   - Pendiente de auditoría estática y prueba en consola.

2. **Selector de imágenes en cuadrícula** — commit `e726e96ba84248eeadf9e7193467f3aa36e8676c`
   - Añadido `source/shellui/folders/source/image_grid.cpp`.
   - Cuadrícula de seis elementos (**2 filas × 3 columnas**), nombres y selección resaltada.
   - Fuentes previstas: almacenamiento interno y USB 0–7.
   - La cuadrícula todavía necesita integración visual completa, revisión de rutas y prueba real.

3. **Icono nX** — commit `5bbd2d0bc22d3c70f9626d1b8e95d395d09f482c`
   - Añadido `source/bootstrapper/assets/images/icons/icon_nx.png`.
   - PNG RGBA blanco con transparencia, basado en el recurso facilitado por el usuario.

4. **Acceso único a nexHEN Toolbox en Ajustes** — commit `452489d46170647b7acbcefd9ace34e91adddf1b`
   - Desactivada la inyección de los accesos superiores de Home y menú rápido.
   - Conservada la ruta de Settings.
   - Título PS5: `nexHEN Toolbox`, sin estrella.

5. **Corrección de reemplazo de URI/icono** — commit `c3f7b0a4e3bdde00f397f5291512ed40f171ea2e`
   - Corregido cálculo de tamaño del bundle para evitar underflow de `size_t`.
   - Ajustada la copia del icono a las rutas de recursos indicadas por el código.
   - Revisar si la copia adicional a la textura RNPS es necesaria o redundante.

6. **Ruta de ajustes para ordenar contenido** — commit `cccba309458cdf25eebea72406d799a5c9761f91`
   - Añadido el recurso `folder_order_settings_xml` y el desvío de página correspondiente.

7. **Evitar duplicación dentro de Toolbox** — commit `c0846bdd8577e627b1a04ae0f681407a4fb30e25`
   - Eliminada la entrada dinámica `id_folder_order` de Toolbox y su branch de renderizado.
   - La intención es mantener «Ordenar contenido» en el menú/flujo de ajustes de carpetas, no duplicarlo dentro de Toolbox.
   - Falta verificar el punto de entrada visible en el menú PS5 y el recorrido completo.

## 3. Requisitos funcionales y estado

Estados: **Pendiente** = no implementado; **En curso** = hay código parcial; **Auditoría** = código presente, requiere revisión; **Prueba PS5** = requiere consola.

### A. Gestión y ordenación de carpetas

- [x] Flujo de ordenación de contenido añadido al código.
- [x] Se retiró la duplicación de «Ordenar contenido» dentro de Toolbox.
- [ ] Verificar que «Ordenar contenido» aparece directamente en el menú PS5 correcto.
- [ ] Verificar selección de carpeta y entrada a la lista de juegos de esa carpeta.
- [ ] Verificar ordenación con L1/R1, guardado y persistencia tras salir/entrar.
- [ ] Auditar IDs, XML, handlers y refresco para evitar colisiones o rutas muertas.
- [ ] Comprobar acciones de crear, editar, eliminar, renombrar y cambiar imagen.
- [ ] Comprobar añadir/sacar juegos y que las opciones de carpetas se muestran directamente en menús PS5 con sus estrellas temporales.

### B. Selector de imágenes local (interno/USB)

Requisitos:
- Seis imágenes visibles simultáneamente, **2 filas × 3 columnas** (3 columnas en cada fila).
- Miniaturas cuadradas sin deformar ni recortar; nombres debajo.
- Navegación con mando y selección visual.
- Fuentes internas y USB `/mnt/usb0` a `/mnt/usb7`.
- L2/R2 cambian de pestaña/fuente según el diseño acordado.
- No mostrar un contador global de imágenes disponibles.

Código presente, pero **no terminado**. Auditorías pendientes:
- [ ] Revisar posición y escala real de panel, miniaturas y etiquetas (actualmente constantes aproximadas en `image_grid.cpp`: panel Y=350, alto=700, imagen=250; centros X=320/960/1600).
- [ ] Verificar que el panel no tapa navegación ni elementos de sistema.
- [ ] Ocultar visualmente la lista original mientras se conserva su estructura, IDs y handlers.
- [ ] Confirmar que `doubled_slashes(path)` es una URI válida para `create_image/LoadAsync`.
- [ ] Revisar liberación de handles/widgets y los casos de handle nulo.
- [ ] Comprobar selección enfocada, cambio de página/fuente, reconstrucción y listas vacías.
- [ ] Confirmar que las etiquetas largas se recortan o ajustan sin solaparse.
- [ ] Probar unidades USB múltiples y desconexión durante el selector.

### C. Búsqueda remota de imágenes

Aún no implementada.

**LaunchBox Games Database**
- [ ] Consultar directamente sin API key.
- [ ] Priorizar imágenes cuadradas.
- [ ] Hasta seis resultados: hasta tres por nombre completo y hasta tres por las dos palabras más largas.
- [ ] Deduplicar; no rellenar huecos artificialmente; mostrar título asociado y permitir selección manual.

**SteamGridDB**
- [ ] Integrar proveedor con API key configurable.
- [ ] Mostrar hasta seis resultados con la misma lógica de relevancia/deduplicación.
- [ ] No registrar ni filtrar la clave en URL, query strings o logs.

**Configuración desde móvil**
- [ ] Estudiar el servidor REST local existente en `source/daemon/source/rest.cpp`.
- [ ] Generar QR en PS5 con una URL local temporal; el QR no contiene la clave.
- [ ] Endpoint local autenticado, token temporal y reutilizable para futuras claves/proveedores.
- [ ] Definir caducidad, validación de origen, límites de petición y almacenamiento seguro de credenciales.
- [ ] No exponer el servicio fuera de la red local sin necesidad.

**Arquitectura de red**
- [ ] Revisar reutilización de `source/daemon/source/http.cpp` (`Downloader::fetch_text`, `Downloader::fetch`).
- [ ] Preferir peticiones desde daemon por IPC en vez de añadir otro cliente HTTP en ShellUI.
- [ ] Diseñar comandos/respuestas IPC en `source/common/headers/ipc.h`, `source/common/source/ipc.cpp` y `source/daemon/source/ipc_server.cpp`.
- [ ] Definir límites de respuesta, errores, timeout y cancelación.

### D. Filtrado de nexHEN y Toolbox

- [x] Desactivados los dos accesos superiores de nexHEN.
- [x] Título PS5 del acceso inferior: «nexHEN Toolbox», sin estrella.
- [ ] Confirmar en código y luego en PS5 que solo queda el acceso de Ajustes.
- [ ] Verificar que el icono blanco transparente se carga en el recurso correcto.
- [ ] Verificar si el recurso RNPS adicional es utilizado.
- [ ] Toolbox debe abrir con acceso directo a **System Logger** y **Toolbox**.
- [ ] System Logger debe abrir directamente los registros, sin pantalla intermedia.
- [ ] Localizar el destino real de System Logger antes de conectarlo: no confundirlo con `source/shellui/toolbox/source/debug_settings.cpp`, que corresponde a Debug Settings.
- [ ] Las opciones nexHEN ajenas a carpetas solo deben aparecer dentro de Toolbox.
- [ ] No duplicar acciones de gestión de carpetas dentro de Toolbox.
- [ ] Ocultar opciones no deseadas sin borrar sus implementaciones originales.

### E. Localización

- [ ] Auditar todas las etiquetas visibles nuevas y existentes que formen parte de los flujos modificados.
- [ ] Completar Multi5 (EN/ES/DE/IT/FR).
- [ ] Eliminar claves duplicadas de traducción solo tras verificar su uso.
- [ ] Verificar idioma activo de la consola y fallback.

## 4. Hallazgos y riesgos técnicos abiertos

1. **Grid y lista original:** el código genera la cuadrícula, pero la lista XML original también se genera. Hay que ocultar la presentación antigua sin romper foco, IDs ni callbacks.
2. **Geometría del grid:** las coordenadas actuales son valores iniciales, no una validación de viewport en PS5.
3. **Rutas de imagen:** no se ha confirmado que la ruta transformada con `doubled_slashes` sea la esperada por el cargador de imágenes.
4. **Selección:** el grid obtiene el índice desde `GetFocusedMenuItem`; verificar que el foco se mantiene sincronizado al navegar por la lista nativa.
5. **Ordenación:** existe un flujo parcial, pero todavía no se ha demostrado que el menú de Ajustes lo invoque correctamente.
6. **System Logger:** destino UI real todavía no localizado. No redirigir a Debug Settings por aproximación.
7. **Icono:** comprobar rutas HBC y RNPS y longitud exacta de URI/reemplazo.
8. **HTTP existente:** el callback SSL `accept_certificate()` devuelve aceptación incondicional. No reutilizar ese comportamiento para nuevos servicios sin revisar el modelo de validación TLS y certificados.
9. **QR/REST:** no diseñar el flujo hasta revisar completamente el servidor REST, autenticación, ciclo de vida y exposición de red.
10. **Compilación:** ninguna de estas modificaciones se considera compilada o validada en PS5.

## 5. Secuencia de trabajo

1. **Prioridad 1:** mantener nexHEN 1.50 sin auto-update y preservar «Ordenar contenido» en OPTIONS sobre una carpeta, con su redirección original a Toolbox. No corregir todavía el fallo de esa redirección.
2. **Prioridad 2:** arreglar el flujo de «Ordenar contenido» desde OPTIONS sobre una carpeta y verificarlo en PS5.
3. **Prioridad 3:** terminar el selector y la gestión USB, con cuadrícula de 2 filas × 3 columnas.
4. **Prioridad 4:** ocultar Toolbox sin romper la ruta contextual de «Ordenar contenido».
5. **Prioridad 5:** integrar las pestañas LaunchBox y SteamGridDB en el selector PNG, con cuadrícula 2 × 3 y tres búsquedas por nombre completo más tres búsquedas por las dos palabras más largas del nombre del juego.
6. Cada prioridad tendrá cambios, revisión, commit y validación independientes. No avanzar si la fase actual no está cerrada.
7. Solo cuando todas las funciones previstas estén completas, compilar el target/branch PS5 y generar `PS5 Folder Manager.elf`; no compilar la variante PS4.
8. Verificar el resultado, registrar tamaño y SHA-256, publicar el ELF y entregar pruebas específicas. No instalarlo sin autorización.

## 6. Registro de sesiones

### 2027-01-02 — creación de la hoja de ruta

- Confirmado HEAD `c0846bdd8577e627b1a04ae0f681407a4fb30e25` en la rama de trabajo.
- Revisado el diff del commit `c0846bdd8577e627b1a04ae0f681407a4fb30e25`: elimina la duplicación de `id_folder_order` en Toolbox.
- Se documentan requisitos, commits, riesgos y orden de implementación.
- Próximo paso: continuar auditoría del código real desde este documento; no asumir que las funciones parciales están terminadas.

---

### 2027-01-02 — publicación de la hoja de ruta en `main`

- Verificado `main` en `509f295a292f9c6e5624471b57f7be05390a5428`.
- Verificado el HEAD de desarrollo en `7d5a90ffce0ea6f688c35ffbccfeaa0104485d33`.
- Comprobado que `HOJA DE RUTA.md` no existía en `main`; no se sobrescribió ningún archivo ni fue necesario crear un backup de un original.
- Publicada una copia actualizada de esta hoja en `main`. El desarrollo funcional sigue en la rama `work/pfm-folder-manager-full-source-2027-01-01`.

---

### Política de ramas — actualización 2027-01-02

- Las ramas de trabajo son temporales y solo se conservarán durante el desarrollo hasta disponer de compilaciones satisfactorias y verificables que el usuario pueda probar en PS5.
- Alcanzado ese hito, los cambios se integrarán en `main`, después de respaldar y verificar los originales que vayan a modificarse.
- `main` será el destino estable/publicado; las ramas de trabajo no son el destino final.

---

### 2027-01-02 — objetivo de compilación PS5

- El usuario confirma que no hace falta volver a compilar la ELF de PS4.
- La compilación que se entregará será la del target/branch PS5 de nexHEN, con nombre exacto `PS5 Folder Manager.elf`.
- La compilación se ejecutará cuando estén completadas las funciones previstas. La indicación del nombre y target no adelanta ese hito.
- No se instalará la build en la consola sin autorización expresa.

---

**Regla de actualización:** cada sesión que produzca cambios debe añadir una entrada fechada en «Registro de sesiones» (CON FECHA Y HORA), actualizar las casillas afectadas y anotar el SHA del commit. Si no hubo cambio verificable, no simular progreso.


### 2027-01-02 — prioridades críticas añadidas

- Añadida como prioridad 1 la protección de versión: nexHEN queda limitado a 1.50 y se deben bloquear actualizaciones superiores, tanto automáticas como manuales.
- Añadida como prioridad 2 la recuperación de la build inicial/backup identificada por SHA-256 y la eliminación de conexiones salientes a Internet.
- Se documenta que LaunchBox y SteamGridDB quedan desactivados mientras se exija funcionamiento sin Internet, ya que son servicios remotos.
- Actualizada la secuencia de trabajo para ejecutar primero estas prioridades.
- Este cambio modifica únicamente la hoja de ruta de `main`; no modifica código fuente ni inicia una compilación.


### 2027-01-02 — secuenciación estricta y prioridades revisadas

- El usuario informa de que nexHEN se actualizó de 1.50 a 2.0. Se eleva a **Prioridad 1 absoluta** impedir futuras actualizaciones por encima de 1.50. No se realizará downgrade automático; cualquier restauración a 1.50 será una operación separada con autorización.
- Se establece como **Prioridad 2** terminar correctamente la funcionalidad USB antes de abordar otros cambios.
- Se establece como **Prioridad 3** ocultar por separado las opciones NextGen/nexHEN no deseadas, preservando código y handlers.
- La recuperación de la build inicial y el modo sin conexiones a Internet pasan a **Prioridad 4**, para no mezclarlo con las fases prioritarias anteriores.
- Se añade una metodología obligatoria: una fase, cambios, commit, revisión y validación independientes; no avanzar si la fase actual no está cerrada.
- Este commit modifica únicamente esta hoja de ruta en `main`; no modifica código fuente ni instala/actualiza nada en PS5.


### 2027-01-02 — corrección de distribución de cuadrícula USB

- Se aclara la orientación solicitada: **2 filas y 3 columnas** (tres imágenes por fila, seis en total). No es una cuadrícula de 3 filas × 2 columnas.
- La prioridad USB debe implementar y validar exactamente esta distribución, con navegación de mando, nombres y selección visual.
- Se mantiene el resto de la secuencia de prioridades sin cambios.


### 2027-01-02 — corrección de las cinco prioridades y ubicación de «Ordenar contenido»

- Reorganizadas las prioridades en cinco fases, eliminando la antigua prioridad duplicada de recuperación/offline.
- Prioridad 1: nexHEN 1.50 sin auto-update y conservación de «Ordenar contenido» en el menú contextual que aparece al pulsar OPTIONS sobre una carpeta. Se conserva su redirección original a Toolbox, sin intentar arreglarla en esta fase.
- Prioridad 2: corregir el fallo de esa redirección y el flujo de «Ordenar contenido».
- Prioridad 3: completar selector y gestión USB.
- Prioridad 4: ocultar Toolbox, preservando las dependencias necesarias para el flujo contextual.
- Prioridad 5: pestañas LaunchBox y SteamGridDB en el selector PNG, cuadrícula 2 × 3 y seis búsquedas por juego (tres por nombre completo y tres por las dos palabras más largas).
- Este cambio actualiza únicamente la hoja de ruta de `main`; no modifica código fuente ni inicia una compilación.


---

## 7. Ramas conservadas y finalidad — 2027-01-02

Estas ramas se mantienen en el repositorio como referencias permanentes. No eliminarlas, renombrarlas, sobrescribirlas ni reutilizarlas para otro trabajo sin autorización expresa.

| Rama | Finalidad | Uso previsto |
|---|---|---|
| `main` | Rama principal actual. Su árbol corresponde a la importación de `experiment/nexhen-v1.50-import`, con `README.md` y esta hoja de ruta conservados. | Desarrollo principal y publicación de cambios aprobados. |
| `backup/main-before-nexhen-v1.50-2027-01-02` | Copia de seguridad del antiguo `main`, anterior al reemplazo por nexHEN v1.50. Conserva el estado íntegro anterior. | Referencia histórica para consultar y recuperar código anterior. Mantener intacta. |
| `experiment/nexhen-v1.50-import` | Rama de la importación original de nexHEN v1.50 que sirvió como base del nuevo `main`. | Referencia de la importación limpia, útil para comparar la base original con cambios posteriores. |
| `work/pfm-folder-images-v1.50` | Rama derivada del experimento con 15 commits adicionales de desarrollo del sistema de imágenes de PS5 Folder Manager. Incluye trabajo de imágenes personalizadas, catálogo, selector/importación y presentación en las tarjetas. | Fuente de cambios candidatos para recuperar e integrar en `main`, previa comparación y revisión. No asumir que sus 15 commits ya están en `main`. |

### Reglas para estas ramas

- Las tres ramas de referencia deben permanecer disponibles aunque sus cambios se integren posteriormente en `main`.
- No hacer merges automáticos ni copiar árboles completos sin revisar el diff.
- Antes de recuperar trabajo de `work/pfm-folder-images-v1.50`, comparar sus 15 commits y archivos modificados con el `main` actual; integrar solo lo necesario y resolver conflictos conservando el comportamiento definido en esta hoja.
- El backup del antiguo `main` es de solo referencia: no usarlo como rama de desarrollo ordinaria.
- Actualizar esta sección si se crea una nueva rama permanente o cambia justificadamente la finalidad de una existente.

### Registro de esta actualización

- Verificadas en GitHub las tres ramas de referencia indicadas en la tabla.
- Confirmado que la hoja de ruta se actualiza en `main`.
- Esta modificación documenta y preserva las ramas; no fusiona ramas, no cambia código fuente y no inicia una compilación.
