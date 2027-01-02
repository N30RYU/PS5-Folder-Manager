# nexHENpng ELF forensic audit

## Original file

- Source: repository root `nexHENpng.elf`; original file is not modified.
- SHA-256: aa2adf4dc4c3b80ac63febf157e95d1660cfb5ef041526ad4c3c38921892fc17
- File identification: ELF 64-bit LSB pie executable, x86-64, version 1 (FreeBSD), dynamically linked, BuildID[md5/uuid]=79b2a9e50f5385b18042c6a8083840b0, stripped

## Recovered executable

- Binwalk recovered a second, valid PS5 ELF at offset 0x1801C (stored as `carved/_nexHENpng.elf.extracted/1801C`).
- SHA-256: 3a8090cb94bcda1026c63f07758c4a7b161c099f849d28ae10ef8094affc904a
- File identification: ELF 64-bit LSB pie executable, x86-64, version 1 (FreeBSD), dynamically linked, BuildID[md5/uuid]=2a44bb1c60fff47325ec4c1103264964, stripped
- The recovered executable is stripped; its dynamic imports and section layout are preserved in `recovered/metadata/`.
- Its dynamic dependencies include PS5 system modules; see `readelf-dynamic-inner.txt`.

## Version and behavior indicators

-         <list_item id="id_config_shortcuts_toolbox_double" title="Double-tap {SHARE}" console="ps4"/>
-         <list_item id="id_config_shortcuts_toolbox_hold" title="Hold {SHARE}"/>
-         <list_item id="id_config_shortcuts_toolbox_off" title="Off"/>
-         <list_item id="id_config_shortcuts_toolbox_ps" title="Double-press PS" console="ps4"/>
-         <list_item id="id_config_shortcuts_toolbox_tap" title="Tap {SHARE}"/>
-       <list id="id_config_shortcuts_toolbox" title="Open Toolbox" detail="Opens the toolbox, even while a game is running">
-       <toggle_switch id="id_config_debug_inject_shellui" title="Load into ShellUI" detail="Off leaves ShellUI stock from the next load, without this toolbox"/>
-     <setting_list id="id_shortcuts" title="Controller Shortcuts" detail="Open the toolbox or cheats from anywhere" icon="buttons">
-   <button id="id_button_update_toolbox" title="Update {NAME_SYM}" detail="Checks for and installs updates" icon="update"/>
-  %s is available. Update it from the toolbox
-  Toolbox",testID:"nx-toolbox"
- /user/data/nexHEN/
- /user/data/nexHEN/assets/
- /user/data/nexHEN/assets/daemon.elf
- /user/data/nexHEN/assets/elfldr.bin
- /user/data/nexHEN/assets/errors.table
- /user/data/nexHEN/assets/folders/
- /user/data/nexHEN/assets/icons/
- /user/data/nexHEN/assets/icons/icon_
- /user/data/nexHEN/assets/icons/icon_folder.png
- /user/data/nexHEN/assets/icons/logo.png
- /user/data/nexHEN/assets/icons/logo_small.png
- /user/data/nexHEN/assets/kstuff-ng.elf
- /user/data/nexHEN/assets/rnps-dumper.elf
- /user/data/nexHEN/assets/services/
- /user/data/nexHEN/assets/services/kstuff.elf
- /user/data/nexHEN/assets/shellui.elf
- /user/data/nexHEN/cheats
- /user/data/nexHEN/cheats/
- /user/data/nexHEN/config.ini
- /user/data/nexHEN/folders.json
- /user/data/nexHEN/latest.elf
- /user/data/nexHEN/latest.elf.tmp
- /user/data/nexHEN/logs
- /user/data/nexHEN/logs/
- /user/data/nexHEN/patches/
- /user/data/nexHEN/patches/patches.zip
- /user/data/nexHEN/payloads.ini
- /user/data/nexHEN/payloads/
- /user/data/nexHEN/pkgs/
- /user/data/nexHEN/playtime.dat
- /user/data/nexHEN/plugins.ini
- /user/data/nexHEN/plugins/
- /user/data/nexHEN/title_names.json
- ; Plugin rules. The Plugins page of the toolbox edits this file
- ; Values are true, false or whole numbers. The toolbox rewrites this file
- </toolbox>
- <toolbox>
- An option set with CURLOPT_TELNETOPTIONS was not recognized/known. Refer to the appropriate documentation.
- OPTIONS 
- Turn on ELF Loader in the toolbox to start SELF payloads
- [Boot] Removed the old /user/data/nexHEN/assets/elfldr.bin
- [Config] Not saving %s: /user/data/nexHEN/config.ini exists but cannot be opened
- [Config] Not saving %s=%d: /user/data/nexHEN/config.ini exists but cannot be opened
- [Mono] BootHelper.Boot is unavailable; toolbox and folder links fall back to the system
- [PlayTime] Could not save /user/data/nexHEN/playtime.dat
- [QuickMenu] Added the toolbox as its own entry in module %d at slot %d, Game Base left stock
- [QuickMenu] Added the toolbox as its own entry: bar module %u, %lu items, pinned first, %lu bytes from %lu of %u source table entries, every stock control left alone (%lu edits)
- [QuickMenu] Could not save the toolbox entry slot %d
- [QuickMenu] Saved the toolbox entry at slot %d
- [RNPS] No decrypt hook, so no toolbox on the home screen or quick menu
- [Settings] The toolbox page did not parse, the Debug Settings row was not added
- [Toolbox] No icon resolver hook, so no toolbox icons
- [Update] %s has no nexHEN-PS5.elf
- [Update] /user/data/nexHEN/latest.elf is %s, newer than %s; loading it
- [Update] Could not keep the update as /user/data/nexHEN/latest.elf: %s
- [Update] Could not start /user/data/nexHEN/latest.elf; booting %s
- [Update] Removing /user/data/nexHEN/latest.elf (%s); %s is newer
- [Update] debug.load_latest is off; /user/data/nexHEN/latest.elf is not loaded
- daemon.elf
- https://github.com/ItsJokerZz/nexHEN/releases/latest/download/nexHEN-PS5.elf
- id_button_update_toolbox
- id_config_shortcuts_toolbox
- nexHEN-PS5.elf
- shellui.elf
- shortcuts.toolbox
- toolbox = 0
- toolbox control
- toolbox.xml
- v1.50

## Compressed/resource carving validation

- Valid zlib streams: 40
- Invalid zlib candidates: 1
- Each valid stream is paired with Binwalk output in the original carved tree; no original carve is replaced.

## Source supplement

- The complete vendored nexHEN v1.50 source tree is copied to `reference/nexHEN-v1.50/` from the pinned experimental import.
- Copying is additive-only. Existing files are not replaced, and no source file is copied into `extraction/nexHENpng/`.
- Upstream tag commit: `d28ee44c20797b213c6fa4b062f8b53acbfb08cc`.

## Limitations

- The recovered inner ELF is stripped. Dynamic symbols identify imports, not the original internal function names.
- A Binwalk ZIP signature is not accepted as an archive unless archive integrity checks pass.
- The carved XZ fragments are retained as raw evidence; they are not treated as independently valid streams unless decompression validates them.
- This workflow performs extraction and static analysis only. It does not patch, compile, or execute PS5 code.
