# nexHENpng — estado de la base de trabajo

## Identidad de los binarios

| Elemento | Resultado |
|---|---|
| ELF original | `/nexHENpng.elf` |
| SHA-256 original | `aa2adf4dc4c3b80ac63febf157e95d1660cfb5ef041526ad4c3c38921892fc17` |
| Formato original | ELF64, little-endian, x86-64, FreeBSD ABI, PIE, stripped |
| Ejecutable interno recuperado | `extraction/nexHENpng/recovered/nexHEN-PS5-inner.elf` |
| SHA-256 interno | `3a8090cb94bcda1026c63f07758c4a7b161c099f849d28ae10ef8094affc904a` |
| Tamaño interno | 9.625.880 bytes |
| Identificación interna | ELF64, x86-64, FreeBSD ABI, PIE, stripped |
| Build ID interno | `2a44bb1c60fff47325ec4c1103264964` |

El ELF interno se recuperó desde el contenido comprimido detectado en el offset `0x1801C`. No es una simple firma ELF falsa: `file` y `readelf` reconocen un ejecutable ELF válido y su tabla dinámica declara módulos del sistema PS5 (`libkernel_sys.sprx`, `libSceNotification.sprx`, `libSceSystemService.sprx`, `libSceSysCore.sprx`, `libSceUserService.sprx`, `libSceLibcInternal.sprx`, `libSceNet.sprx` y `libkernel_web.sprx`).

## Qué se ha extraído y conservado

- El ELF original no se ha modificado.
- Se conserva la extracción inicial completa en `extraction/nexHENpng/`.
- Se conserva una copia canónica del ejecutable PS5 interno en `recovered/nexHEN-PS5-inner.elf`; su SHA-256 se verifica contra el archivo recuperado por Binwalk.
- Se han extraído las secciones ELF del ejecutable interno en `recovered/inner-sections/`.
- Se han guardado encabezados, segmentos, secciones, imports dinámicos, símbolos dinámicos, relocations, notas/build ID, strings ASCII/UTF-16LE y resultados de Binwalk en `recovered/metadata/`.
- La auditoría validó 40 flujos zlib de 41 candidatos. El candidato restante falla la comprobación de checksum y se conserva sin modificar como evidencia.
- Los dos fragmentos XZ tallados y el candidato ZIP no se consideran archivos completos válidos por sí solos. Se mantienen como tallas originales; no se usan como dependencias ni como recursos recuperados válidos.
- El inventario y los SHA-256 de los archivos tallados están en `recovered/metadata/carved-inventory.json`.

## Correlación funcional observada en el binario

Las cadenas del ELF interno confirman referencias a:

- `/user/data/nexHEN/` y sus subdirectorios `assets`, `plugins`, `payloads`, `logs`, `pkgs`, `patches` y `cheats`.
- `/user/data/nexHEN/assets/shellui.elf` y `/user/data/nexHEN/assets/daemon.elf`.
- `/user/data/nexHEN/latest.elf` y el endpoint oficial `https://github.com/ItsJokerZz/nexHEN/releases/latest/download/nexHEN-PS5.elf`.
- Elementos de interfaz relacionados con `OPTIONS`, Toolbox, shortcuts, carpetas e iconos.
- La cadena de versión `v1.50`.

**Consecuencia:** este binario contiene lógica y referencias de auto-update; que la consola no haya descargado una actualización no demuestra que el mecanismo esté ausente. También conserva rutas heredadas `/user/data/nexHEN`. No se ha cambiado ninguna de estas conductas.

El ELF está stripped. La tabla dinámica permite identificar imports, pero no devuelve los nombres originales de las funciones internas. El análisis estático aporta referencias útiles; para localizar funciones concretas será necesario correlacionar el desensamblado con el código fuente v1.50.

El inventario de tipos de archivo de la extracción encuentra **un solo ELF independiente completo**: el ejecutable interno recuperado. Las cadenas `shellui.elf` y `daemon.elf` son referencias a ficheros que el payload espera encontrar en `/user/data/nexHEN/assets/`; no se han recuperado como ELF independientes desde este contenedor. Sus fuentes sí están disponibles en `reference/nexHEN-v1.50/source/shellui/` y `reference/nexHEN-v1.50/source/daemon/`, respectivamente, por lo que podrán compilarse desde el código v1.50.

## Fuente suplementaria incorporada en main

Ruta: `reference/nexHEN-v1.50/`

Procedencia:
- Repositorio upstream: `ItsJokerZz/nexHEN`.
- Tag: `v1.50`.
- Commit upstream: `d28ee44c20797b213c6fa4b062f8b53acbfb08cc`.
- Snapshot de importación usado: `593b1b72ab2a3f74805d5671be595179144c4f5a`.

Verificación del traslado:
- 1.484 archivos de origen.
- 1.484 archivos presentes en la copia de `main`.
- 0 archivos ausentes.
- 0 diferencias de SHA entre los blobs del snapshot de origen y los de la copia en `main`.
- Tamaño total de los blobs: 43.975.870 bytes.

La copia se hizo de forma aditiva con `rsync --ignore-existing`. Los tres archivos que coincidían con reglas de ignore se añadieron explícitamente al índice, sin reemplazar archivos. Ningún archivo de `extraction/nexHENpng/` se usó como destino de la copia del código fuente.

La fuente incluye, entre otros:
- `source/bootstrapper/`
- `source/daemon/`
- `source/shellui/` (incluye `folders/`, `mono/`, `toolbox/`, `home/` y sus scripts)
- `source/common/`
- `assets/deps/` con las dependencias vendorizadas en el snapshot.

Las revisiones exactas de los submódulos vendorizados están en `reference/nexHEN-v1.50/IMPORT-MANIFEST.txt`.

## Requisitos y limitaciones para compilar

La documentación upstream indica Linux/WSL, LLVM 15 o superior (Clang 21 o superior para construir libc++), y el SDK `ps-payload-dev/sdk-nxg` instalado para PS5 en `/opt/ps-payload-sdk/ps5`.

**No se ha ejecutado una compilación.** Antes de hacerlo hay que preparar el SDK/toolchain en GitHub Actions y adaptar el proceso de dependencias para que use las revisiones fijadas del manifiesto. El script upstream `source/build_project.sh` llama a `tools/prerequisites.sh`, que comprueba y actualiza dependencias contra sus HEAD upstream más recientes; ejecutarlo sin control rompería la reproducibilidad del snapshot.

No se debe interpretar el código fuente vendorizado como si ya fuese una compilación reproducible. Tampoco se ha demostrado todavía que el ELF interno pueda reconstruirse byte por byte desde ese código.

## Regla para futuras builds PFM

Cada build final deberá:
1. Compilar `shellui.elf`.
2. Compilar `daemon.elf`.
3. Compilar los demás ELF internos requeridos.
4. Incorporar esos binarios recién compilados dentro del ELF contenedor.
5. Generar `PS5 Folder Manager v0.1.elf`.
6. Extraer de nuevo los ELF internos del contenedor y comprobar igualdad byte por byte mediante SHA-256.
7. Rechazar la entrega si falla cualquier comparación.

Esta preparación no ha cambiado el ELF original, no ha parcheado el código fuente y no ha generado ningún ELF nuevo.
