# rgbkey

Maps the MSI GL66's keyboard-RGB-level key - fn+F8 (raw scancode `e0 8e`, unknown to
`atkbd`/`msi_wmi`) to `KEY_PROG1`, which X already resolves to a proper
`XF86Launch1` keysym.

## Install

```bash
make install
```

## Verify

```bash
xev            # press the key, look for XF86Launch1
```

## Uninstall

```bash
make uninstall
```
