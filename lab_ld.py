Import("env")
import os, re

lab = os.path.join(env["PROJECT_DIR"], "lab.ld").replace("\\", "/")

def swap(item):
    if isinstance(item, str):
        return re.sub(r'[^\s,=]*fsp\.ld', lab, item)
    if isinstance(item, (tuple, list)):
        return type(item)(swap(x) for x in item)
    return item

env.Replace(LINKFLAGS=[swap(f) for f in env["LINKFLAGS"]])
env.Depends("$BUILD_DIR/${PROGNAME}.elf", lab)
