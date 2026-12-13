"""Read-only verification of the encode against its soundtrack and shot timing."""
from pathlib import Path
import numpy as np, json, subprocess as sp, sys
project = Path(__file__).resolve().parents[1]
file = sys.argv[1] if len(sys.argv)>1 else project / "Godiva's Hymn (2026).mp4"
assert Path(file).is_file()
info=json.loads(sp.check_output(['ffprobe','-v','error','-of','json','-show_streams','-show_format',file]))
video, audio=info['streams']
for stream in (video,audio):
 print({k:stream.get(k) for k in 'codec_name width height color_space color_primaries color_transfer channels sample_rate avg_frame_rate duration nb_frames bit_rate start_time'.split() if k in stream})
print('file bytes',info['format']['size'])
assert (video['width'],video['height'],video['avg_frame_rate'])==(1920,1080,'60/1')
assert abs(float(audio['duration'])-209.16)<.03
assert abs(float(video['duration'])-209.16)<.03
assert int(audio['channels'])==2
def mono(path):
 return np.frombuffer(sp.check_output(['ffmpeg','-v','error','-xerror','-i',path,'-map','0:a:0','-ac','1','-ar','16000','-f','f32le','-']),dtype='<f4')
raw=mono(project.parent / "shared" / "Song.mp3")
enc=mono(file)
print('audio lengths after 16 kHz decoding',len(raw)/16000,len(enc)/16000)
for at in (1,17,45,89,121,146,183,203):
 x=raw[at*16000:(at+4)*16000]
 y=enc[at*16000:(at+4)*16000]
 similarity=np.dot(x,y)/np.sqrt(np.dot(x,x)*np.dot(y,y))
 print(f'{at:3}s source correlation = {similarity:.5f}')
 assert similarity>.96
pts=sp.check_output(['ffprobe','-v','error','-select_streams','v','-show_entries','packet=pts_time','-of','csv=p=0',file])
timestamps=np.sort(np.fromstring(pts.decode().strip(),sep='\n'))
dif=np.abs(np.diff(timestamps)-1/60)
assert dif.max()<.000002
assert len(timestamps)==int(video['nb_frames'])
command=['ffmpeg','-nostdin','-v','error','-xerror','-threads','5','-i',file,'-map','0:v','-vf','scale=128:72:flags=area,format=gray','-fps_mode','passthrough','-f','rawvideo','-']
with sp.Popen(command,stdout=sp.PIPE) as proc:
 n=0
 prior=None
 diffs=[]
 luma=[]
 contrast=[]
 while frame:=proc.stdout.read(128*72):
  row=np.frombuffer(frame,dtype='uint8').astype('int16')
  n+=1
  luma.append(row.mean())
  contrast.append(row.std())
  if prior is not None:
   diffs.append(float(np.abs(row-prior).mean()))
  prior=row
 assert proc.wait()==0
print('frames decoded',n,'start',timestamps[0],'end',timestamps[-1],flush=True)
assert n==len(timestamps)
diffs=np.asarray(diffs)
contrast=np.asarray(contrast)
luma=np.asarray(luma)
where=np.where((luma<6)|(contrast<3))[0]
print('very dark or uniform frames',where)
print('min motion',diffs.min(),'at',diffs.argmin()/60,'max',diffs.max(),'at',diffs.argmax()/60)
deltas=np.diff(np.flatnonzero(diffs>.24))
print('longest near-static run',deltas.max(),'frames')
assert deltas.max()<25
# Between the two fades the server explosion has an intentional white flash.
interior=where[(where>31)&(where<n-29)]
assert np.all((timestamps[interior]>=183.16)&(timestamps[interior]<183.25)&(luma[interior]>220))
print("Confirmed explosion flash at",timestamps[interior])
print('Checks passed.')
