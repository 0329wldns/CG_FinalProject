# Run from repository root: python tools/bake_ryu.py VIDEO pose_landmarker_full.task
import sys
import mediapipe as mp, cv2, numpy as np
V=mp.tasks.vision
d=V.PoseLandmarker.create_from_options(V.PoseLandmarkerOptions(base_options=mp.tasks.BaseOptions(model_asset_path=sys.argv[2]),running_mode=V.RunningMode.VIDEO))
v=cv2.VideoCapture(sys.argv[1])
a=[]
for i in range(411):
 ok,f=v.read()
 if i<205: continue
 r=d.detect_for_video(mp.Image(image_format=mp.ImageFormat.SRGB,data=cv2.cvtColor(cv2.resize(f[:,350:1550],(600,540)),cv2.COLOR_BGR2RGB)),i*33)
 a.append([[p.x,p.y,p.z] for p in r.pose_world_landmarks[0]])

a=np.asarray(a) @ np.array([[-.8,0,.6],[0,-1,0],[-.6,0,-.8]])
def unit(x):return x/np.linalg.norm(x,axis=-1,keepdims=True)
p=np.array([np.median(a[max(i-2,0):i+3],axis=0) for i in range(len(a))])
p=np.array([np.average(p[max(i-2,0):i+3],axis=0,weights=[3-abs(j-i) for j in range(max(i-2,0),min(len(a),i+3))]) for i in range(len(a))])
v=unit(np.stack([p[:,11:13].mean(1)-p[:,23:25].mean(1),p[:,12]-p[:,11],p[:,24]-p[:,23]]+[p[:,j+2]-p[:,j] for j in [11,13,12,14,23,25,24,26]],axis=1))
feet=np.stack([sign*.1*v[:,2]+.44*(v[:,k]+v[:,k+1]) for sign,k in [(-1,7),(1,9)]],axis=1)
# Transfer support between the pivot foot and the stride foot.
f=np.arange(len(a))+205
u=np.clip((f-297)/21,0,1);u=u*u*(3-2*u)
stride=np.median((feet[:,1]-feet[:,0])[101:108],axis=0)
stride[0]=0
root=-feet[:,0]*(1-u[:,None])+(stride-feet[:,1])*u[:,None]
root[:,1]=.09-feet[:,:,1].min(1)
root[:,0]*=.35
root[:,2]-=root[0,2]
assert np.isfinite(v).all() and len(v)==206
with open('CG_FinalProject/Objects/RyuMotion.inl','w') as o:
 print('// Johnmaxmena2, Hyun-jin Ryu Pitching motion.webm, frames 205-410, CC BY-SA 4.0',file=o)
 print('// https://commons.wikimedia.org/wiki/File:Hyun-jin_Ryu_Pitching_motion.webm',file=o)
 print('// https://creativecommons.org/licenses/by-sa/4.0/ - filtered MediaPipe 3D directions and reconstructed root.',file=o)
 for r,row in zip(root,v):
  print('    {{ '+', '.join('{'+','.join('%.5ff'%x for x in q)+'}' for q in [r,*row])+' }},',file=o)
