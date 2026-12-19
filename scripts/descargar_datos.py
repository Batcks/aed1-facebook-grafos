#!/usr/bin/env python3
"""Descarga facebook_combined.txt.gz de SNAP, lo descomprime en data/ y comprueba su formato.

Uso:  python3 scripts/descargar_datos.py [--fichero RUTA_GZ_LOCAL]
Solo usa la biblioteca estandar.  Resultado: data/facebook_combined.txt
"""
import argparse
import gzip
import shutil
import sys
import urllib.request
from pathlib import Path

URL = "https://snap.stanford.edu/data/facebook_combined.txt.gz"
DATA = Path(__file__).resolve().parent.parent / "data"
DESTINO = DATA / "facebook_combined.txt"


def comprobar(ruta: Path) -> None:
    """Informa de lineas, ids, bucles, aristas repetidas y aristas en ambos sentidos."""
    aristas = set()
    lineas = bucles = repetidas = 0
    ids = set()
    for linea in ruta.read_text().splitlines():
        if not linea.strip() or linea.startswith("#"):
            continue
        u, v = map(int, linea.split()[:2])
        lineas += 1
        ids.update((u, v))
        if u == v:
            bucles += 1
            continue
        a = (u, v)
        if a in aristas:
            repetidas += 1
        aristas.add(a)
    en_ambos = sum(1 for (u, v) in aristas if (v, u) in aristas) // 2
    sin_orientar = {tuple(sorted(a)) for a in aristas}
    print(f"Lineas de arista:            {lineas}")
    print(f"Vertices distintos:          {len(ids)}  (id min {min(ids)}, id max {max(ids)})")
    print(f"IDs contiguos 0..n-1:        {len(ids) == max(ids) + 1 and min(ids) == 0}")
    print(f"Bucles:                      {bucles}")
    print(f"Lineas repetidas exactas:    {repetidas}")
    print(f"Aristas en ambos sentidos:   {en_ambos}")
    print(f"Aristas no dirigidas unicas: {len(sin_orientar)}")
    print("Compara estas cifras con SNAP: 4039 nodos y 88234 aristas.")


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--fichero", help="usar un .gz local en vez de descargar")
    args = ap.parse_args()

    DATA.mkdir(exist_ok=True)
    gz = DATA / "facebook_combined.txt.gz"
    if args.fichero:
        shutil.copy(args.fichero, gz)
    elif not gz.exists():
        print(f"Descargando {URL} ...")
        urllib.request.urlretrieve(URL, gz)
    with gzip.open(gz, "rb") as f_in, open(DESTINO, "wb") as f_out:
        shutil.copyfileobj(f_in, f_out)
    print(f"Escrito {DESTINO}\n")
    comprobar(DESTINO)
    return 0


if __name__ == "__main__":
    sys.exit(main())
