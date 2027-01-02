# Upstream nexHEN v1.50

This project pins the upstream nexHEN source at tag `v1.50`, commit `d28ee44c20797b213c6fa4b062f8b53acbfb08cc`.

The source is attached as a Git submodule at `upstream/nexHEN-v1.50`. Clone this repository with:

```sh
git clone --recurse-submodules https://github.com/N30RYU/PS5-Folder-Manager.git
```

If already cloned:

```sh
git submodule update --init --recursive
```

The upstream source contains PS4 and PS5 code. This project targets PS5; use the upstream PS5 build target and review the upstream build documentation before building. The submodule is pinned to v1.50 and will not silently follow upstream updates.
