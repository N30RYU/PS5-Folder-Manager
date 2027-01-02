# Base de trabajo: nexHEN v1.50

## Fuente importada

- Repositorio original: https://github.com/ItsJokerZz/nexHEN
- Tag: `v1.50`
- Commit exacto: `d28ee44c20797b213c6fa4b062f8b53acbfb08cc`
- Ruta dentro de este repositorio: `upstream/nexHEN-v1.50/`
- Manifiesto de submódulos: `upstream/nexHEN-v1.50/IMPORT-MANIFEST.txt`

La fuente completa está **copiada como archivos normales**, no como submódulo Git. Se importaron también los 16 submódulos en sus revisiones fijadas por el tag v1.50. La comprobación del árbol Git confirmó 1.787 entradas bajo la ruta importada, 1.484 blobs y cero gitlinks.

No se ha mezclado el contenido de la rama `main` ni se ha importado la rama `release` actual del upstream. La importación se hizo desde el tag y se verificó el SHA del commit antes de copiar.

## Estructura y uso

El código fuente, herramientas, recursos, documentación y dependencias se encuentran dentro de `upstream/nexHEN-v1.50/`.

Documentación upstream:
- `README.md`
- `docs/building.md`
- `docs/configuration.md`
- `docs/features.md`
- `docs/toolbox.md`
- `docs/troubleshooting.md`
- `CHANGELOG.md`

El proyecto derivado se compila únicamente para **PS5**. El árbol original conserva componentes compartidos y archivos PS4 porque forman parte del código upstream; eso no autoriza a generar una build PS4.

## Requisitos de compilación upstream

La guía oficial de esta versión es `upstream/nexHEN-v1.50/docs/building.md`. Describe:
- Linux o Windows mediante WSL.
- Herramientas de host: bash, make, git, curl, wget, xz-utils, Python 3 y clang-format.
- LLVM 15 o superior; la guía recomienda LLVM 23. La construcción de libc++ del SDK requiere Clang 21 o superior.
- SDK `ps-payload-dev/sdk-nxg`, con los SDK PS4 y PS5 instalados bajo `/opt/ps-payload-sdk/`.
- Construcción e instalación de libc++ del SDK.

El comando upstream para seleccionar el target PS5 es:

```sh
cd upstream/nexHEN-v1.50
./source/build_project.sh ps5
```

**No ejecutar todavía una compilación.** La propia guía upstream advierte que el proceso de build actualiza las dependencias a los commits más recientes. Antes de compilar hay que auditar ese comportamiento y fijar el uso de las 16 revisiones importadas; de lo contrario, una build podría dejar de corresponder exactamente con la base v1.50.

## Límites de esta importación

- Esto es una importación de fuente, no una build compilada ni validada en PS5.
- Se ha conservado intacto el comportamiento upstream de v1.50, incluido su mecanismo de actualización. Desactivarlo es una modificación posterior y prioritaria; no se ha alterado el snapshot de referencia.
- No se han reaplicado cambios antiguos de PS5 Folder Manager porque antes hay que compararlos individualmente contra esta base exacta y descartar cualquier código procedente de v2.0.
- El archivo `nexHEN.elf` que permanece en la raíz es un artefacto preexistente. Esta importación no demuestra que corresponda a v1.50 ni lo sustituye.
- `main` permanece como rama de referencia con la hoja de ruta, README y ELF preexistente. El trabajo de importación está aislado en `experiment/nexhen-v1.50-import`.

## Siguiente trabajo técnico

1. Auditar el proceso de actualización de dependencias del build y preservar las revisiones del manifiesto.
2. Comparar el código previo de PS5 Folder Manager con esta base v1.50, archivo por archivo; no copiar cambios sin verificar su procedencia.
3. Aplicar las modificaciones específicas de PS5 Folder Manager en commits separados, siguiendo la hoja de ruta.
4. Desactivar y comprobar todos los mecanismos de auto-update antes de considerar utilizable la build derivada.
5. Compilar exclusivamente PS5 cuando la fase correspondiente esté autorizada y lista.
