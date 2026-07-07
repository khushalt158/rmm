## Dev Environment Setup

1. Install vcpkg and Meson

vcpkg 
```html
https://learn.microsoft.com/en-us/vcpkg/get_started/get-started?pivots=shell-powershell
```

On windows
```bash
choco install meson
```
2. Install dependencies

Use this if baseline error:
```bash
vcpkg x-update-baseline --add-initial-baseline
```

```bash
vcpkg install
```

3. Create builddir

```bash
meson setup builddir --native-file meson-vcpkg.ini
```

4. Compile

```bash
meson compile -C builddir
```
