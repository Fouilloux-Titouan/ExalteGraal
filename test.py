import re, subprocess

N = 1000
rows = []

for rf in ["GAUSSIAN", "UNIFORM"]:
    for tf in ["LINEAR", "TANH"]:
        subprocess.run(["make", "-s", f"RANDOM_FUN={rf}", f"TRANSFORM_FUN={tf}"], check=True)
        w1 = w2 = eq = s1_tot = s2_tot = 0
        for s in range(N):
            out = subprocess.check_output(["./project", "-n", "10", "-s", str(s)], text=True)
            s1, s2 = map(int, re.search(r"FIN \| P1:(\d+) P2:(\d+)", out).groups())
            s1_tot += s1
            s2_tot += s2
            if s1 > s2:
                w1 += 1
            elif s2 > s1:
                w2 += 1
            else:
                eq += 1
        rows.append((
            f"{rf} + {tf}",
            f"{w1} ({w1/N*100:.1f}%)",
            f"{w2} ({w2/N*100:.1f}%)",
            f"{eq} ({eq/N*100:.1f}%)",
            f"{s1_tot/N:.2f}",
            f"{s2_tot/N:.2f}",
        ))

headers = ["Configuration", "Victoires J1", "Victoires J2", "Égalités", "Moy. J1", "Moy. J2"]
widths = [max(len(headers[i]), max(len(r[i]) for r in rows)) for i in range(len(headers))]

def fmt(cols):
    return " | ".join(cols[i].ljust(widths[i]) for i in range(len(cols)))

sep = "--".join("-" * w for w in widths)
print(f"\nRésultats sur {N} parties par configuration :\n")
print(fmt(headers))
print(sep)
for r in rows:
    print(fmt(r))