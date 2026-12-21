# Simshell

## Syntax

```bash
cd("~/home");
```

```bash
let NAME: Text "sda";
ls("-l", "-i", "/dev").pipe<grep($"{NAME}")>.append_to_file(@"sda_root_devs.txt").parallel<>;
```
