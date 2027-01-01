"""Unified panel. Separate bench and replay. Keep failure logs and prevent concurrent tasks. """
import os,sys,subprocess,tkinter as tk,ctypes as ct,datetime,queue,threading,signal
from tkinter import ttk,messagebox,filedialog
from pathlib import Path
from preview import CTRL,CODES,LABELS,folder
P=Path(__file__).resolve().parent; ROOT=P.parent
bg='#F3F7FA';navy='#163552';blue='#005C91';brown='#8F420C';gray='#436079'
k32=ct.WinDLL('kernel32',use_last_error=True)
k32.CreateMutexW.restype=ct.c_void_p
mutex=k32.CreateMutexW(None,False,r'Local\StudyRfly6cPanel_v1')
if not mutex or ct.get_last_error()==183:
    ct.windll.user32.MessageBoxW(0,'Panel already open. Use the existing window. ','Research bench',0)
    raise SystemExit
win=tk.Tk()
win.title('Research bench  |  Pixhawk 6C  ·  RflySim3D')
win.configure(bg=bg)
win.geometry('886x670');win.minsize(850,645)
win.option_add('*Font',('Segoe UI',10))
def label(parent,txt,size=10,col=navy,bgcolor=bg,b=False):
    return tk.Label(parent,text=txt,fg=col,bg=bgcolor,font=('Segoe UI',size,'bold' if b else 'normal'),anchor='w',justify='left')
def button(par,t,fn,c=blue):
    return tk.Button(par,text=t,command=fn,fg='white',bg=c,activebackground='#286088',activeforeground='white',relief='flat',padx=12,pady=5,cursor='hand2')
def row(parent=win):
    r=tk.Frame(parent,bg=bg);r.pack(fill='x',padx=24,pady=4);return r
band=tk.Frame(win,bg=navy);band.pack(fill='x')
label(band,'Trajectory tracking   /   6C Bench and 3D replay',16,'white',navy,True).pack(side='left',padx=22,pady=12)
label(band,'Simulation only    ·    No motor output',10,'#DFECF8',navy).pack(side='right',padx=22)
groups=['12 s   Sine and circle','60 s   Inspection','100 s   Circle, four controllers']
sets=[list(range(1,7)),[7,8],list(range(9,13))]
r=row()
label(r,'1    Select case',12,blue,b=True).pack(side='left',pady=6)
hint=label(r,'');hint.pack(side='right')
r=row()
def combo(parent,options,w):
    c=ttk.Combobox(parent,values=options,width=w,state='readonly',font=('Segoe UI',10))
    c.current(0);c.pack(side='left',padx=(0,10));return c
group=combo(r,groups,23)
case=combo(r,[' '],30)
ctrl=combo(r,CTRL,16)
def select(event=None):
    ix=group.current()
    choices=sets[ix]
    case['values']=[f'{i:02d}    '+LABELS[i-1] for i in choices]
    case.current(2 if ix==0 else 0)
    ctrl['values']=CTRL if ix==2 else CTRL[:1];ctrl.current(0)
    hint.configure(text=['Main controller  ·  About 1 min per run','Main controller  ·  About 4 min per run','Four branches  ·  Display selection only  ·  About 17 min per run'][ix])
    cut.set(False);crop.configure(state='normal' if ix==2 else 'disabled')
def chosen():return sets[group.current()][case.current()]
def location():
    path=ROOT/'New_Runs'
    if not path.is_dir():path=ROOT/'Bundled_Runs'
    if not path.is_dir():path=ROOT
    os.startfile(str(path))
r=row()
label(r,'2    6C Bench run',12,blue,b=True).pack(side='left',pady=5)
label(r,'Remove propellers and disconnect motor power. USB only. Close QGC and CopterSim. ',10,brown).pack(side='right')
r=row()
buttons=[]
def add(r,t,fn,c=blue):
    btn=button(r,t,fn,c);btn.pack(side='left',padx=(0,10));buttons.append(btn)
def start_live(what):
    if what=='check':return launch(['probe.py'])
    if not messagebox.askokcancel('Bench setup','Confirm that the propellers are removed, motor power is disconnected and the same 6C is on USB power only. \nNo motor power. Virtual trajectory only. '):return
    ids=str(chosen()) if what=='one' else ','.join(map(str,sets[group.current()])) if what=='group' else 'all'
    launch(['live.py',ids,str(ctrl.current())],True)
add(r,'Check 6C',lambda:start_live('check'));add(r,'Run selected case',lambda:start_live('one'));add(r,'Run series',lambda:start_live('group'));add(r,'Run all 12 cases',lambda:start_live('all'),navy)
button(r,'Open results',location,gray).pack(side='right')
r=row()
label(r,'3    3D replay only',12,blue,b=True).pack(side='left',pady=5)
label(r,'Verified recordings only. No serial access or new measurements. ',10,gray).pack(side='right')
r=row()
speed=combo(r,['1 speed','0.5 speed','2 speed'],10)
cut=tk.BooleanVar(value=False)
crop=tk.Checkbutton(r,text='First 12 s',variable=cut,bg=bg,fg=navy,activebackground=bg)
crop.pack(side='left',padx=6)
def replay(custom=False):
    if custom:
        selected=filedialog.askdirectory(title='Select a run folder containing 49 or 410',initialdir=str(ROOT))
        if not selected:return
        src=Path(selected)
    else:
        src=ROOT/'Bundled_Runs'
        if not src.exists():src=ROOT/'Previous_Runs'
    if not (folder(src,chosen())/'result.json').is_file():return messagebox.showerror('Recording unavailable','No record for this case. Check the batch and case number. ')
    launch(['preview.py',str(src),str(chosen()),str(ctrl.current()),['1','.5','2'][speed.current()],str(int(cut.get()))])
add(r,'Replay bundled data',replay,navy);add(r,'Choose recording',lambda:replay(True),navy)
group.bind('<<ComboboxSelected>>',select)
group.current({'12':0,'60':1,'100':2}.get(sys.argv[1] if len(sys.argv)>1 else '',0));select()
r=row()
status=label(r,'Ready    /    Try the bundled replay before connecting the controller. ',10,blue,b=True)
status.pack(side='left')
proc=None;events=queue.Queue()
def abort():
    if proc and proc.poll() is None:
        if not messagebox.askokcancel('Stop','Stop this task and keep the records? Incomplete runs must be excluded from the results. '):return
        try:proc.send_signal(signal.CTRL_BREAK_EVENT)
        except OSError:messagebox.showinfo('Stop in the console','Press Ctrl+C in the console that launched the panel. ')
stop=button(r,'Stop task',abort,brown);stop.pack(side='right');stop.configure(state='disabled')
text=tk.Text(win,height=9,bg='#10283D',fg='#ECF5FB',wrap='word',relief='flat',font=('Segoe UI',10),padx=12,pady=9)
text.pack(fill='both',expand=True,padx=24,pady=(2,9))
def log(s):
    text.configure(state='normal');text.insert('end',s);text.see('end');text.configure(state='disabled')
log('Bench runs are slower than real time. Four-branch scores use the first 12 s of a 100 s record. \nTarget rate is 60 updates per second. Interpolation leaves feedback and statistics unchanged. \n')
label(win,'toolchain    '+os.environ.get('RFROOT',os.environ.get('PSP_PATH','Not set')),9,gray).pack(fill='x',padx=24,pady=(0,7))
def launch(args,is_live=False):
    global proc
    if proc is not None:return
    target=ROOT/'Logs';target.mkdir(exist_ok=True)
    file=target/(datetime.datetime.now().strftime('%Y%m%d_%H%M%S_%f')+'_'+args[0]+'.log')
    cmd=[sys.executable,'-B','-X','utf8','-u',str(P/args[0]),*args[1:]]
    try:
        proc=subprocess.Popen(cmd,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,encoding='utf8',errors='replace',cwd=ROOT,creationflags=subprocess.CREATE_NEW_PROCESS_GROUP,env=dict(os.environ,PYTHONIOENCODING='utf-8'))
    except OSError as e:return messagebox.showerror('Start failed',str(e))
    status.configure(text='Running    /    '+args[0]+'    See progress below',fg=blue)
    for btn in buttons:btn.configure(state='disabled')
    for c in (group,case,ctrl,speed):c.configure(state='disabled')
    stop.configure(state='normal');crop.configure(state='disabled')
    def worker(p):
        with file.open('w',encoding='utf8') as fp:
            for line in p.stdout:
                fp.write(line);fp.flush();events.put(line)
        events.put(p.wait())
    threading.Thread(target=worker,args=(proc,),daemon=True).start()
def pulse():
    global proc
    while not events.empty():
        v=events.get_nowait()
        if isinstance(v,str):log(v);continue
        proc=None
        for btn in buttons:btn.configure(state='normal')
        for c in (group,case,ctrl,speed):c.configure(state='readonly')
        stop.configure(state='disabled');crop.configure(state='normal' if group.current()==2 else 'disabled')
        status.configure(text='Completed    /    Log saved' if not v else f'Stopped or failed    /    Exit code {v}. Check logs.',fg=brown if v else blue)
    win.after(120,pulse)
win.protocol('WM_DELETE_WINDOW',lambda:messagebox.showinfo('Task in progress','Stop the current task first. ') if proc else win.destroy())
pulse()
win.mainloop()
