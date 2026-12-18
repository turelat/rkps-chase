from reference import run
from pathlib import Path
import subprocess,os,difflib,sys
binary=sys.argv[1] if len(sys.argv)>1 else ('./game.exe' if os.name=='nt' else './game')
for case in sorted(Path('tests').glob('*.in')):
    seed,*answers=case.read_text().splitlines()
    expected=run(int(seed),answers)
    case.with_suffix('.log').write_text(expected)
    actual=subprocess.run([binary,seed],input='\n'.join(answers)+'\n',text=True,
                          capture_output=True,check=True,timeout=5).stdout
    case.with_suffix('.actual').write_text(actual)
    if actual!=expected:
        raise AssertionError(''.join(difflib.unified_diff(expected.splitlines(True),actual.splitlines(True))))
    print(case.stem,'OK')
