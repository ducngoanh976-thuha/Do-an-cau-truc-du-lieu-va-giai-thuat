"""Bien dich 12 bai, doi chieu 93 test goc voi ket qua trong bang moi.
Chay: python kiem_tra.py (can g++ trong PATH).
"""
from pathlib import Path
import itertools, math, re, subprocess, tempfile, shutil

ROOT = Path(__file__).resolve().parent


def kiem_tra(bai, text, expected):
    lines = text.strip().splitlines()
    old = expected.strip().splitlines()
    if bai in (1, 4):
        assert lines[-1] == old[-1].replace('Total moves:', 'Tong so buoc:')
        moves = old[:-1]
        if moves:
            n = (len(moves)+1).bit_length()-1
            pegs = [list(range(n,0,-1)), [], []]
            width = max(12, n*3+2)
            rows = [l for l in lines if re.match(r'^\d+\s', l)]
            assert len(rows)==len(moves)+1
            def state(row):
                return [list(map(int,s.split())) if s.strip()!='Rong' else [] for s in [row[10+j*width:10+(j+1)*width] for j in range(3)]]
            assert state(rows[0])==pegs
            for k, (move,row) in enumerate(zip(moves, rows[1:]),1):
                m=re.fullmatch(r'Move disk (\d+): ([ABC]) -> ([ABC])',move)
                disk,a,c=m.groups(); a,c=ord(a)-65,ord(c)-65; disk=int(disk)
                assert pegs[a].pop()==disk
                assert not pegs[c] or pegs[c][-1]>disk
                pegs[c].append(disk)
                assert int(row[:10])==k and state(row)==pegs
    elif bai==2:
        assert lines[-3:]==old
    elif bai==3:
        perms=[l[46:].strip() for l in lines if re.match(r'^\d+\s+Hoan vi\s',l)]
        assert perms==old[:-1] and lines[-1]==old[-1]
    elif 5<=bai<=8:
        assert lines[-1]=='KET QUA: '+old[-1]
    elif bai==9:
        assert lines[2]==old[0]
        for l,e in zip(lines[-4:],old[1:]):
            name,cmp,writes,ok,t=l.split()
            assert f'{name} comparisons={cmp} writes={writes} sorted={ok}'==e
            assert float(t)>=0
    elif bai==10:
        assert lines[-1]==old[-1]
        assert [l.split()[-1] for l in lines if re.match(r'^\d+\s',l) and l.split()[-1]!='-']==old[:-1]
    else:
        assert lines[-1].removeprefix('KET QUA: ')==old[-1]


def main():
    total=0
    with tempfile.TemporaryDirectory() as tmp:
        tmp=Path(tmp)
        for bai in range(1,13):
            exe=tmp/f'Bai{bai:02}.exe'
            subprocess.run(['g++','-std=c++11','-O2','-Wall','-Wextra','-Werror',str(ROOT/'src'/f'P1_Bai{bai:02}.cpp'),'-o',str(exe)],check=True)
            cases=sorted((ROOT/'tests_goc'/f'Bai{bai:02}').glob('*/input.txt'))
            for f in cases:
                shutil.copyfile(f,tmp/f'intest{bai}.txt')
                subprocess.run([str(exe)],cwd=tmp,check=True,timeout=60)
                try:
                    kiem_tra(bai,(tmp/f'outtest{bai}.txt').read_text(),f.with_name('output.txt').read_text())
                except AssertionError:
                    raise AssertionError(f'Bai {bai}: {f.parent.name}')
                total+=1
            print(f'Bai {bai:02}: {len(cases)}/{len(cases)} PASS',flush=True)
    assert total==93
    print(f'Tong: {total}/{total} PASS')

if __name__=='__main__':
    main()
