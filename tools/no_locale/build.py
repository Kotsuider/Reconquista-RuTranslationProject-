"""Build an experimental CP932 import shim; original executable stays intact."""
from pathlib import Path
import struct, subprocess, hashlib, os
import pefile
ROOT=Path(__file__).resolve().parents[2]
HERE=Path(__file__).resolve().parent
src=ROOT/'レコンキスタ.exe'
out=ROOT/'レコンキスタ_nolocale.exe'
p=pefile.PE(str(src))
hooks={'GetACP','GetOEMCP','MultiByteToWideChar','WideCharToMultiByte','CreateFileA','GetFileAttributesA','DeleteFileA','CreateDirectoryA','SetCurrentDirectoryA','CopyFileA','TextOutA','GetTextExtentPoint32A','CreateFontIndirectA'}
hooks.update({'CreateWindowExA','SetWindowTextA'})
os.environ['PATH']=r'C:\msys64\mingw32\bin'+os.pathsep+os.environ['PATH']
lines=['LIBRARY reko932','EXPORTS']
changed=[]
for d in p.DIRECTORY_ENTRY_IMPORT:
    dll=d.dll.decode().split('.')[0]
    if dll.upper() not in {'KERNEL32','GDI32','USER32'}:continue
    changed.append(d)
    for i in d.imports:
        if not i.name:raise RuntimeError('Ordinal import unsupported')
        n=i.name.decode()
        lines.append(f' {n}='+('h'+n if n in hooks else dll+'.'+n))
(HERE/'reko932.def').write_text('\n'.join(lines)+'\n')
subprocess.run([r'C:\msys64\mingw32\bin\gcc.exe','-shared','-Os','-nostdlib','-Wl,--entry,_DllMain@12','-Wl,--kill-at','-o',str(ROOT/'reko932.dll'),str(HERE/'reko932.c'),str(HERE/'reko932.def'),'-lkernel32','-lgdi32','-luser32'],check=True)
b=bytearray(src.read_bytes())
align=lambda x,a:(x+a-1)//a*a
last=p.sections[-1]
va=align(last.VirtualAddress+max(last.Misc_VirtualSize,last.SizeOfRawData),p.OPTIONAL_HEADER.SectionAlignment)
raw=align(len(b),p.OPTIONAL_HEADER.FileAlignment)
header=last.get_file_offset()+40
if header+40>p.OPTIONAL_HEADER.SizeOfHeaders:raise RuntimeError('No section header space')
payload=b'reko932.dll\0'
b.extend(bytes(raw-len(b)))
b.extend(payload+bytes(align(len(payload),p.OPTIONAL_HEADER.FileAlignment)-len(payload)))
b[header:header+40]=struct.pack('<8sIIIIIIHHI',b'.cp932\0\0',len(payload),va,align(len(payload),p.OPTIONAL_HEADER.FileAlignment),raw,0,0,0,0,0x40000040)
struct.pack_into('<H',b,p.FILE_HEADER.get_field_absolute_offset('NumberOfSections'),len(p.sections)+1)
struct.pack_into('<I',b,p.OPTIONAL_HEADER.get_field_absolute_offset('SizeOfImage'),align(va+len(payload),p.OPTIONAL_HEADER.SectionAlignment))
struct.pack_into('<I',b,p.OPTIONAL_HEADER.get_field_absolute_offset('CheckSum'),0)
for d in changed:struct.pack_into('<I',b,d.struct.get_field_absolute_offset('Name'),va)
out.write_bytes(b)
q=pefile.PE(str(out));q.OPTIONAL_HEADER.CheckSum=q.generate_checksum();q.write(str(out))
print('Source SHA256:',hashlib.sha256(src.read_bytes()).hexdigest())
print('Built:',out)
print('Hooks:',', '.join(sorted(hooks)))

