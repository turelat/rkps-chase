from pathlib import Path
import base64
src = Path('screen.html.in').read_text(encoding='utf8')
code = base64.b64encode(Path('game.wasm').read_bytes()).decode()
Path('index.html').write_text(src.replace('@WASM@',code),encoding='utf8')
