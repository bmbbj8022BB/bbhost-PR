# 이어 붙인 긴 문장(여러 줄 "..." "...")의 사전 키를 전체 문장으로 맞춘다.
# 예전 도구가 첫 줄 조각만 키로 넣어서, 게임이 찾는 전체 문장과 안 맞았다.
# 사용: python tools/fix_joined_keys.py 파일1.cpp 파일2.cpp ...   (tools/ko_dict.py 끝에 블록을 씀, 다시 돌려도 안전)
import re, sys, os
BEGIN = '# ---- ko_joined BEGIN (fix_joined_keys.py가 만듦, 손대지 마) ----'
END = '# ---- ko_joined END ----'
here = os.path.dirname(os.path.abspath(__file__))
dict_path = os.path.join(here, 'ko_dict.py')
txt = open(dict_path, encoding='utf-8').read()
txt = re.sub(re.escape(BEGIN) + r'.*?' + re.escape(END) + r'\n?', '', txt, flags=re.S)
open(dict_path, 'w', encoding='utf-8', newline='').write(txt)
sys.path.insert(0, here)
import ko_dict
KO = ko_dict.KO

def unq(s):
    return re.sub(r'\\(.)', lambda m: {'n': '\n', 't': '\t', '"': '"', '\\': '\\', "'": "'"}.get(m.group(1), m.group(1)), s)

def groups(path):
    src = open(path, encoding='utf-8', errors='replace').read()
    i = 0; n = len(src); toks = []
    while i < n:
        c = src[i]
        if c in ' \t\r\n': i += 1
        elif src.startswith('//', i):
            while i < n and src[i] != '\n': i += 1
        elif src.startswith('/*', i): i = src.index('*/', i) + 2
        elif c == '"':
            j = i + 1
            while src[j] != '"': j += 2 if src[j] == '\\' else 1
            toks.append(('S', unq(src[i + 1:j]))); i = j + 1
        elif c == "'":
            j = i + 1
            while src[j] != "'": j += 2 if src[j] == '\\' else 1
            toks.append(('C', '')); i = j + 1
        else: toks.append(('P', c)); i += 1
    res = []; k = 0
    while k < len(toks):
        if toks[k][0] == 'S':
            j = k; frs = []
            while j < len(toks) and toks[j][0] == 'S': frs.append(toks[j][1]); j += 1
            res.append(frs); k = j
        else: k += 1
    return res

new = {}
for p in sys.argv[1:]:
    try: gs = groups(p)
    except Exception as e:
        print('건너뜀(읽기 실패):', p, e); continue
    for frs in gs:
        if len(frs) < 2: continue
        s = ''.join(frs)
        if s in KO or s in new: continue
        if frs[0] in KO: new[s] = KO[frs[0]]
with open(dict_path, 'a', encoding='utf-8', newline='') as f:
    f.write('\n' + BEGIN + '\n_JOINED = {\n')
    for k, v in new.items(): f.write('    %r: %r,\n' % (k, v))
    f.write('}\nfor _k, _v in _JOINED.items():\n    KO.setdefault(_k, _v)\n' + END + '\n')
print('이어 붙인 문장 키 %d개 추가' % len(new))
