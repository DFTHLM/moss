import os
import re
import subprocess

OUTPUT_FILE = "/home/matej/projects/moss/diagrams/includes.puml"
SRC_DIR = "/home/matej/projects/moss/src"

files = []

with open(os.path.join(OUTPUT_FILE), "w") as f:
    f.write("@startuml\nskinparam linetype ortho\nskinparam backgroundColor white\n\n")

    for pkg in os.listdir(SRC_DIR):
        pkg_path = os.path.join(SRC_DIR, pkg)
        if not os.path.isdir(pkg_path):
            continue

        f.write(f"package {pkg} {{\n")
        for fname in os.listdir(pkg_path):
            name, ext = os.path.splitext(fname)
            if ext == ".h":
                files.append(os.path.join(pkg_path, fname))
                if name != "kernel":
                    f.write(f"    class {name} {{}}\n")
        f.write("}\n")

    for file in files:
        with open(file, 'r') as header:
            content = header.read()

        includes = re.findall(r'^\s*#include\s+"([^"]+)"', content, re.MULTILINE)

        original, _ = os.path.splitext(file)
        original = original.split('/')[-1]

        for include in includes:
            classname, _ = os.path.splitext(include)
            classname = classname.split('/')[-1]

            f.write(f"{original} -d-> {classname}\n")

        f.write('\n')

    f.write("\n@enduml")

subprocess.run(["plantuml", "-tsvg", OUTPUT_FILE], check=True)
