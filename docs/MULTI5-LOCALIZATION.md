# Multi5 localization

## Target languages
- English (en)
- Spanish (es)
- French (fr)
- German (de)
- Italian (it)

## Scope
All user-visible PS5 Folder Manager strings must be covered: Toolbox navigation; folder/game OPTIONS; folder creation, rename, delete, sorting and image selection; dialogs, confirmations, errors and notifications; update prompts; settings, help and status messages; and strings rendered by XML, JavaScript or native C++.

Game-provided names and other user/content data must not be translated.

## Implementation rules
1. Audit inherited nexHEN language facilities and the PS5 system-language API before choosing the runtime language source. Do not guess SDK symbols, enum values or ABI signatures.
2. Use one localization catalogue and stable string identifiers. Avoid scattered language checks and inline translated literals.
3. Resolve the console language through a verified API, normalize it to one of the five supported locales, and use English as fallback for unsupported or unavailable locales.
4. Keep translations separate from control flow, URLs, IDs, filesystem paths, configuration keys and protocol values.
5. Preserve UTF-8 and verify font glyph coverage for accented characters.
6. Keep strings parameterizable for dynamic values; avoid concatenating translated sentence fragments where word order differs.
7. Audit every visible string in native C++, XML and JavaScript. Multi5 is incomplete while any PFM-owned visible string remains untranslated.
8. Keep localization changes on this branch, separate from functional fixes. Do not merge into main or replace the stable PS5 ELF as part of this work.

## Initial source audit
The current shell UI contains user-visible literals directly in native C++ and in XML/JavaScript-generated UI. Confirmed examples include folder/game OPTIONS labels, rename prompts, Toolbox page labels and update-related text. The inspected source does not establish a complete PFM-owned localization catalogue.

The runtime language source and exact PS5 SDK call have not yet been verified. Therefore no language detection implementation or translated runtime strings should be added until that interface is confirmed.

## Acceptance criteria
- All five catalogues contain the same complete set of string identifiers.
- Runtime language selection follows the PS5 system language and falls back to English safely.
- No missing-key output, untranslated PFM-owned string, mojibake or unsupported glyphs.
- Dynamic values, IDs, paths and URLs remain unchanged by translation.
- Long French and German strings do not clip, overlap or break navigation.
- Localization can be reverted independently without affecting folder management or the stable build.