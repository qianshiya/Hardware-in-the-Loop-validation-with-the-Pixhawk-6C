from pathlib import Path
import csv,json,datetime,re
from docx import Document
from docx.shared import Cm,Pt,RGBColor
from docx.enum.text import WD_TAB_ALIGNMENT
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.enum.style import WD_STYLE_TYPE
from docx.enum.table import WD_TABLE_ALIGNMENT,WD_CELL_VERTICAL_ALIGNMENT
f=Path(__file__).resolve().parents[1]; p=f/'Portable'
pic=f/'Screenshots'
def read(file):
 with file.open(encoding='utf-8-sig',newline='') as a:return list(csv.DictReader(a))
data=p/'Bundled_Runs/By_Duration'
integrity=read(data/'Integrity.csv')
results=read(data/'Summary.csv')
equal=read(data/'Consistency.csv')
playback=(f/'Run_Logs/Corrected_Short_Replay.log').read_text(encoding='utf-8-sig')
match=re.search(r'sent=(\d+) wall=([.\d]+)s mean=([.\d]+)Hz p95=([.\d]+)ms max=([.\d]+)ms',playback)
assert match
sent,sec,hz,p95,maximum=match.groups()
doc=Document();s=doc.sections[0]
s.page_width=Cm(21);s.page_height=Cm(29.7)
s.left_margin=s.right_margin=Cm(2.1);s.top_margin=Cm(1.96);s.bottom_margin=Cm(1.95)
s.header_distance=s.footer_distance=Cm(.93)
navy='123350';blue='005D91';rust='983E03';ink='223647';gray='425E76'
def el(n,**a):
 e=OxmlElement('w:'+n)
 for k,v in a.items():e.set(qn('w:'+k),str(v))
 return e
def font(r,size,col,b=False):
 r.font.name='Calibri';r.font.size=Pt(size);r.font.bold=b;r.font.color.rgb=RGBColor.from_string(col)
 r._element.get_or_add_rPr().rFonts.set(qn('w:eastAsia'),'Calibri')
def style(name,size,col,b=False,pre=0,post=5,lh=1.1):
 st=doc.styles[name] if name in doc.styles else doc.styles.add_style(name,WD_STYLE_TYPE.PARAGRAPH)
 font(st,size,col,b)
 pf=st.paragraph_format;pf.space_before=Pt(pre);pf.space_after=Pt(post);pf.line_spacing=lh
for t in [('Normal',10.8,ink),('Heading 1',20,navy,True,0,9,1.12),('Heading 2',13,blue,True,7,4,1.14),('Kicker',10,rust,True,0,4),('Small',9.5,gray,False,2,4,1.2),('Cell',10.5,ink,False,0,0,1.17),('Lead',11.4,navy,True,2,6,1.12)]:style(*t)
for area,side in [(s.header,'bottom'),(s.footer,'top')]:
 q=area.paragraphs[0];q.style='Small';q.paragraph_format.tab_stops.add_tab_stop(Cm(16.7),WD_TAB_ALIGNMENT.RIGHT)
 if side=='bottom':q.add_run('Quadrotor tracking    /    User guide\tPixhawk 6C    +    RflySim')
 else:
  q.add_run('USB bench     ·     Simulation only\tFINAL     /     ')
  q._p.append(el('fldSimple',instr='PAGE'));q.add_run('    /    ');q._p.append(el('fldSimple',instr='NUMPAGES'))
 bd=el('pBdr');bd.append(el(side,val='single',sz=6,space=4,color='A8BFD0'));q._p.get_or_add_pPr().append(bd)
def para(x,n='Normal'):return doc.add_paragraph(x,n)
def page(i,title,tag):
 q=para(f'{i:02d}    /    {tag}','Kicker')
 if i>1:q.paragraph_format.page_break_before=True
 para(title,'Heading 1')
def h(x):para(x,'Heading 2')
def small(x):para(x,'Small')
def note(tag,x):
 q=doc.add_paragraph();q.paragraph_format.left_indent=Cm(.23);bd=el('pBdr');bd.append(el('left',val='single',sz=18,color=rust,space=6));q._p.get_or_add_pPr().append(bd)
 font(q.add_run(tag+'   '),11.2,rust,True);q.add_run(x)
def img(glob,w,caption):
 q=doc.add_paragraph();q.alignment=1;q.paragraph_format.space_after=Pt(0);q.paragraph_format.line_spacing=1
 sh=q.add_run().add_picture(str(sorted(pic.glob(glob))[0]),width=Cm(w));sh._inline.docPr.set('descr',caption)
 q=para(caption,'Small');q.alignment=1
def table(header,rows,widths,numeric=(),sz=10.2):
 t=doc.add_table(rows=0,cols=len(header));t.alignment=WD_TABLE_ALIGNMENT.CENTER;t.autofit=False
 for j,w in enumerate(widths):t.columns[j].width=Cm(16.68*w/sum(widths))
 margins=el('tblCellMar')
 for side in ['top','bottom','left','right']:margins.append(el(side,w=68,type='dxa'))
 t._tbl.tblPr.append(margins)
 for i,row in enumerate([header]+rows):
  tr=t.add_row();pr=tr._tr.get_or_add_trPr();pr.append(el('cantSplit'))
  if not i:pr.append(el('tblHeader'))
  for j,(c,x) in enumerate(zip(tr.cells,row)):
   c.width=Cm(16.68*widths[j]/sum(widths));c.vertical_alignment=WD_CELL_VERTICAL_ALIGNMENT.CENTER
   c._tc.get_or_add_tcPr().append(el('shd',fill=navy if not i else 'E9F1F7' if i%2 else 'F6F9FB'))
   pp=c.paragraphs[0];pp.style='Cell'
   if j in numeric:pp.alignment=2
   font(pp.add_run(str(x)),sz,'FFFFFF' if i==0 else blue if j==0 else ink,i==0 or j==0)
wall=sum(float(x['elapsed_s']) for x in integrity)
cpu=sum(float(x['board_s']) for x in integrity)
long=[float(x['elapsed_s'])/60 for x in integrity if int(x['case_id'])>8]
gap=max(float(v['max_axis_integration_error_m']) for v in integrity)
compare=max(float(x['max_position_delta_vs_previous_m']) for x in equal)
assert len(results)==40 and len(integrity)==12 and len(long)==4

page(1,'Pixhawk 6C hardware-in-the-loop guide',' Quick start    ·    Releases 4.9 and 4.10')
para(f'Replay a completed trajectory at normal speed before starting a bench run. A live run computes a new record on the flight controller.','Lead')
img('Panel.png',13.65,'Fig. 1   Select a series, case and controller at the top. The next two sections control bench tests and replay.')
h('Replay a recording')
para(f'Extract Portable.zip in full. Open StartPanel.cmd and select case 03 in the 12 s series. Click Replay bundled data and wait for the climbing turn. Select case 09 in the 100 s series for several turns. Replay needs no board.','Normal')
h('Run a test on the Pixhawk 6C')
para(f'Remove all propellers and disconnect motor power. Connect the disarmed board by USB only. Close QGroundControl and CopterSim. Click Check Pixhawk 6C. Once both modules respond, click Run selected case.','Normal')
note('Scope',f'The board waits for a host request. Only the virtual aircraft moves. This setup does not arm the aircraft, drive motors or initiate flight on power-up.')
page(2,'Choosing a 12, 60 or 100 s run',' Case index    ·    Duration, module and display')
para(f'Durations are in seconds. The integration step is 0.1 ms. Each block returned to the host spans 50 or 100 ms of simulation time.','Lead')
table(['Cases', 'Time', 'Trajectory and conditions', 'Board module'],[['01 / 02', '12 s', 'Sine, clean / noisy', 'paper49, FSMC–SCFO'], ['03 / 04', '12 s', 'Clean circle, nominal / 50% perturbation', 'paper49, FSMC–SCFO'], ['05 / 06', '12 s', 'Noisy circle, nominal / 50% perturbation', 'paper49, FSMC–SCFO'], ['07 / 08', '60 s', 'Inspection, clean / noisy', 'paper49, FSMC–SCFO'], ['09 / 10', '100 s', 'Clean circle, nominal / 50% perturbation', 'paper410, four branches'], ['11 / 12', '100 s', 'Noisy circle, nominal / 50% perturbation', 'paper410, four branches']],[2.2, 1.8, 7.1, 5.6],sz=9.4)
h('Why do two sets of results cover 12 seconds?')
para(f'Cases 03–06 run the main controller for 12 s independently. Cases 09–12 run all four controllers for 100 s and also score the first 12 s. Each branch includes 120,001 samples through the 12 s endpoint. The former uses integral RMSE and the latter uses sample RMSE.','Normal')
para(f'For a short four-controller demonstration, choose a 100 s case, select a controller and check First 12 s only before replay. This setting never shortens the bench test. Changing the display leaves the four inputs and parameter sets intact.','Normal')
h('Coverage of the original modules')
para(f'Release 4.9 runs FSMC–SCFO for sine, circle and inspection. Release 4.10 runs four branches for circles only. No other sine or inspection controller was tested on the board. Gains were unchanged. Fig. 8 covers nominal and perturbed circles without noise. Noisy circles are listed separately.','Normal')
note('Suggested order',f'Start with 03, try 07, then select 09–12 as needed. Run series covers one group. Run all 12 cases covers all three groups.')
page(3,'From board detection to position feedback',' Bench connection    ·    USB only')
h('Step 1    Check the board and software')
para(f'The test used Windows x64, CopterSim Free 5.0.2, RflySim3D UE4 Free 5.02 and Python 3.12.10. The board used COM8 on the test PC. The port may change. The SD card was readable. The existing custom PX4 1.13.2 firmware provided both modules. No update was required.','Normal')
table(['Panel output', 'Interpretation'],[['PX4_FMU_V6C    /    1.13.2', 'Board and firmware family match. Stock builds may lack the modules.'], ['SYS_HITL = 1    /    SYS_AUTOSTART = 1001', 'Quadrotor simulation is selected. The board must be disarmed.'], ['P49STATUS bench-v1', 'The 4.9 main controller responds.'], ['P410STATUS v1', 'The 4.10 four-controller module responds. The last value varies with state.']],[7.1, 9.6],sz=9.4)
h('Step 2    Let the launcher start the simulation')
para(f'Wait for the 3D window. The launcher loads the custom DLL and opens CopterSim. Do not click Start Simulation again. The launcher closes its own CopterSim instance after each case and opens a new one for the next case.','Normal')
img('49_mission_23.0s_CopterSim.png',10.45,'Fig. 2   Clean inspection in CopterSim. The model field shows StudyView49. The lower right shows position and attitude.')
para(f'The board modules exchange blocks with the host over USB. CopterSim uses Simulink&DLL_SIL. Sensor and PWM counters do not count these exchanges. Follow the panel log and trace.csv for progress.','Small')
page(4,'Reading the aircraft motion',' 3D view    ·    Sine, climb and inspection')
img('49_circle_7.0s_RflySim3D.png',12.2,'Fig. 3   Case 03, circular climb. The camera follows the vehicle. Watch the scenery and the reported coordinates.')
para(f'Grasslands replay adds 8.25 m for terrain and clearance. The three sine coordinates move in phase. Their display adds another 2 m. The original coordinates enter the feedback and statistics. The circle follows x = sin(0.4t), y = cos(0.4t), z = 0.1t, covering 0.76 turns in 12 s and 6.37 turns in 100 s.','Normal')
img('49_mission_23.0s_RflySim3D.png',12.2,'Fig. 4   Case 07 during the turn at about 23 s. Display interpolation may introduce a short delay.')
para(f'The six phases are takeoff, transit, arc observation, second transit, hover and return. Hover from 40 to 45 s is intentional. CopterSim uses a down-positive axis, so a negative value can correspond to a positive climb.','Normal')
para(f'Rotor animation estimates speed from total thrust. No physical rotor speed was measured. QGroundControl is outside the loop and its map can remain still during a valid run.','Small')
page(5,'Display timing and numerical fidelity',' Implementation    ·    Block computation and replay')
para(f'Each four-branch 100 s run took {min(long):.1f}–{max(long):.1f} min. The 12 completed runs took {wall/60:.1f} min in total, with {100*cpu/wall:.1f}% on the board. Interruptions and gaps between batches are excluded.','Lead')
h('Division of work')
table(['Component', 'Function', 'Effect on results'],[['Board C code', 'paper49 and paper410 solve the controller and model in blocks.', 'The solver, step and parameters stay fixed. Display rate does not change them.'], ['CopterSim C plugins', 'StudyView49 and StudyView410 integrate position and maintain a display state.', 'The viewer interpolates between poses. The loop receives the original block endpoints.'], ['C++ player', 'Replay.exe sends timed updates to the first local RflySim3D window.', 'It targets 60 Hz at 0.5×, 1× or 2× speed without running the controller again.'], ['Python interface', 'Handles checks, case selection, USB, integrity and scoring.', 'It preserves the tested protocol for board communication.']],[3.3, 6.4, 7],sz=9.4)
h('Checking the display changes')
para(f'Feeding the earlier records into the new plugins reproduced the position feedback with a difference of 0 m over 240 single-branch and 1,000 four-branch frames. An independent comparison of the new board traces with the earlier records appears in By_Duration/Consistency.csv.','Normal')
note('Replay timing',f'For corrected case 03 the C++ player sent {sent} frames in {float(sec):.2f} s, averaging {float(hz):.2f} Hz. The 95th percentile interval was {float(p95):.2f} ms and the maximum was {float(maximum):.2f} ms. These are sender timings. GPU frame rates were not measured.')
para(f'Live display trails by about one block. During a USB delay the viewer holds the last valid state. Use replay to show the complete path. It reads completed records with matching hashes. Stopping replay leaves them intact.','Small')
page(6,'Bench results',' Results    ·    12 runs, 24 trajectories and 40 window scores')
para(f'Position RMSE is in metres. The integration step on the 6C is 0.1 ms. Display interpolation is excluded.','Lead')
h('paper49    Eight independent FSMC–SCFO runs')
table(['ID','Case','Time','Integral RMSE','Frames','Minutes'],[[r['case_id'],r['condition'].replace('_',' '),r['s']+' s',f"{float(r['bench_RMSE_m']):.6f}",z['frames'],f"{float(z['elapsed_s'])/60:.2f}"] for r,z in zip(results[:8],integrity[:8])],[1,5,1.9,3.4,2.4,3],(2,3,4,5),9.3)
h('paper410    Two windows for each circular run')
T=[]
for i in range(9,13):
 for t in (12,100):
  v=[r for r in results if int(r['case_id'])==i and int(r['s'])==t]
  assert len(v)==4
  T.append([str(i).zfill(2),str(t)+' s']+[f"{float(y['bench_RMSE_m']):.6f}" for y in v])
table(['ID','Window','FSMC–SCFO','PID','ADRC','SMC'],T,[1.45,2.1,3.75,3.12,3.12,3.16],(1,2,3,4,5),9.5)
para(f'Each branch uses sample RMSE over 120,001 points for 12 s and 1,000,001 for 100 s. The independent short cases use integral RMSE. Check the definition before comparing the last digits.','Small')
note('Interpretation',f'The clean perturbed case still differs from Table 9. The original engineering parameters and references were retained. Repeating a project run alone cannot establish agreement with the article.')
page(7,'Running on another Windows PC',' Migration and troubleshooting    ·    Keep the configured board')
h('Transfer the full archive')
para(f'Copy Portable.zip to a Windows x64 PC, verify its digest and extract to a short writable path such as D:\\RflyPaper. All three groups share Core and the records. Keep the package together and launch only after extraction.','Normal')
table(['Step', 'Action and expected result'],[['1   Environment', 'Install a compatible RflySim toolchain. Run Verify.cmd. It checks PSP_PATH and common paths. If prompted, enter the directory containing CopterSim, RflySim3D and Python38.'], ['2   Dependencies', 'Python38 contained CPython 3.12 x64 on the test PC. For that version only, use InstallOffline.cmd if dependencies are missing. It installs locally. Other versions need compatible packages.'], ['3   Replay', 'Open StartPanel.cmd. Select 03 and Replay bundled data. Keep one default local 3D viewer open. Close CopterSim during replay.'], ['4   Board', 'Connect the same disarmed 6C by USB only. Click Check Pixhawk 6C. After both checks pass, try 03. The initial run requires write access to CopterSim\\external\\model for the StudyView DLL.'], ['5   Results', 'Click Open results. New recordings are in New_Runs under a timestamp. The originals are in Bundled_Runs. Choose 12s, 60s or 100s in By_Duration.']],[3.7, 13],sz=9.4)
h('Troubleshooting')
para(f'For a busy serial port, close QGroundControl, other panels and serial utilities. If the modules are absent, check the board and custom firmware. A stock build can have the same version number. For a DLL conflict, check the installation path and file versions before proceeding. The launcher does not overwrite conflicting files.','Normal')
note('Validation scope',f'The package and isolated dependencies were tested in another directory on the original PC. A second physical PC was not tested. Portable.zip contains no flashing utility, device backup or automatic flight routine.')
page(8,'Interrupted runs and data checks',' Run history    ·    Integrity and provenance')
h('What happened in the original batches')
para(f'The first batch completed cases 01–05. RflySim3D received an exit request before the first frame of 06. Its header-only record remains incomplete. After display and computation were separated, case 06 ran from the start in the second batch. Cases 01–05 were retained.','Normal')
para(f'Closing the viewer can leave USB computation running. Use Stop task to stop it. An interruption or timeout preserves the directory without a retry. Never splice partial CSV files. Check that the previous process has exited before starting another run.','Normal')
h('Checking a record')
para(f'Checks cover completion flags, SHA-256, sequence numbers, time, integrated velocities and board predictions. The maximum single-axis integration difference was {gap:.3e} m. Against releases 4.9 and 4.10, the maximum blockwise position difference was {compare:.3e} m. Neither check uses display frames.','Normal')
table(['Location', 'Contents'],[['By_Duration/Integrity.csv', 'Frame count, elapsed time, retries, integration difference and trace hash.'], ['By_Duration/Provenance.csv', 'Source batch for each recording and its original trace digest.'], ['By_Duration/Summary.csv', 'Errors, controllers and methods across all windows. Each duration also has its own summary.'], ['49 or 410, trace.csv', 'Recorded exchanges in simulation seconds. Four rows per sequence in 410 represent the four controllers.'], ['Each case, result.json', 'The complete flag must be true. Exclude incomplete runs from analysis.'], ['Version_Archive, Build_Source, Validation', 'Full repository only. Use these to trace the original work and builds. Routine use requires only Portable.']],[6, 10.7],sz=9.4)
para(f'Here HIL denotes a non-real-time feedback loop between a physical 6C and CopterSim. RflySim3D displays the state. The test did not validate a real-time PX4 sensor-to-actuator loop.','Small')
doc.core_properties.title='Pixhawk 6C hardware-in-the-loop guide'
doc.core_properties.author='Trajectory tracking project'
doc.save(f/'Pixhawk6C_HIL_User_Guide.docx')
