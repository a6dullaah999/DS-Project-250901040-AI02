import sys
sys.path.insert(0, "data_scripts")
import generate_names as g

def key(name):
    out = ""
    for ch in name.lower():
        if ch == " ":
            if out and out[-1] != " ":
                out += " "
            continue
        if ch in "aeiouhwy":
            continue
        if out and out[-1] == ch:
            continue
        out += ch
    return out.rstrip()

print("first names:", len(g.FIRST_NAMES), " surnames:", len(g.LAST_NAMES))
for n in (10000, 25000, 50000, 100000):
    names = [l.strip() for l in open("data/names_%d.txt" % n) if l.strip()]
    print(n, "distinct names:", len(set(names)),
          " distinct phonetic keys:", len(set(key(x) for x in names)))
