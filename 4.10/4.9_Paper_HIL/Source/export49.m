% From the inspection model retain onlyProposedControllerand its feedback loop, Remove comparison branches. 
root49=fileparts(fileparts(mfilename('fullpath')));
src49=fullfile(fileparts(root49),'4.6','04_Model_and_Source');
addpath(src49);addpath('D:/Study/skills/tools/ADRC-Toolbox');addpath(genpath('D:/Study/skills/tools/FOMCON-matlab'));
tmp49=tempname; mkdir(tmp49); cd(tmp49);
Simulink.fileGenControl('set','CacheFolder',tmp49,'CodeGenFolder',tmp49,'createDir',true);
run(fullfile(src49,'init.m'));
model49='Bench49';
copyfile(fullfile(src49,'author_inspection_noise.slx'),fullfile(tmp49,'Bench49.slx'));
load_system(model49);
retain=[104 411 75 88 74 1538 1539 1543 1544 1541 1542 3811 81 3006 3007 1534 91 1536];
blocks=find_system(model49,'SearchDepth',1,'Type','Block');
for k49=1:numel(blocks)
 if ~ismember(str2double(get_param(blocks{k49},'SID')),retain)
    delete_block(blocks{k49});
 end
end
% Remove dangling lines left after deleting logs andcontrollerconnections. 
for z49=1:3
 lines49=find_system(model49,'SearchDepth',1,'FindAll','on','Type','line');
 for k49=1:numel(lines49)
    try
      if get_param(lines49(k49),'SrcPortHandle')==-1 || all(get_param(lines49(k49),'DstPortHandle')==-1)
        delete_line(lines49(k49));
      end
    catch
    end
 end
end
for term49=["plantScale44","power_mu","noise49","dist49"]
  t49=Simulink.Parameter(1);t49.CoderInfo.StorageClass='ExportedGlobal';eval(term49+"=t49;");
end
clear t49
power_mu.Value=5;
constants49=find_system(model49,'LookUnderMasks','all','FollowLinks','off','BlockType','Constant','Value','error');
assert(~isempty(constants49));
for k49=1:numel(constants49),set_param(constants49{k49},'Value','plantScale44');end
for pair49=[74,1538;81,3006]'
  b49=Simulink.ID.getHandle(sprintf('Bench49:%d',pair49(1)));
  g49=Simulink.ID.getHandle(sprintf('Bench49:%d',pair49(2)));
  port49=get_param(g49,'PortHandles');srcp49=get_param(b49,'PortHandles');
  if get_param(port49.Inport,'Line')~=-1,delete_line(get_param(port49.Inport,'Line'));end
  if pair49(1)==74,n49='noise49';else,n49='dist49';end
  gain49=add_block('simulink/Math Operations/Gain',[model49 '/' n49 '_scale'],'Gain',n49);
  ports49=get_param(gain49,'PortHandles');
  add_line(model49,srcp49.Outport(1),ports49.Inport,'autorouting','on');
  add_line(model49,ports49.Outport,port49.Inport,'autorouting','on');
end
for tag49=["Omega","Theta","U"]
 sink49=find_system(model49,'SearchDepth',1,'BlockType','ToWorkspace','VariableName',tag49);
 ports49=get_param(sink49{1},'PortHandles');
 source49=get_param(get_param(ports49.Inport,'Line'),'SrcPortHandle');
 dst49=add_block('simulink/Sinks/Out1',model49+"/Log"+tag49);
 port49=get_param(dst49,'PortHandles');add_line(model49,source49,port49.Inport,'autorouting','on');
end
set_param(model49,'SystemTargetFile','ert.tlc','Solver','ode4','FixedStep','0.0001','GenCodeOnly','on','GenerateReport','off','MatFileLogging','off','SignalLogging','off','CodeInterfacePackaging','Nonreusable function','SupportNonFinite','on','SupportContinuousTime','on');
try,set_param(model49,'InstructionSetExtensions','None');catch,end
save_system(model49);
slbuild(model49);
dest49=fullfile(root49,'Source','Generated_Source');
if ~isfolder(dest49),mkdir(dest49);end
copyfile(fullfile(tmp49,'Bench49_ert_rtw','*.c'),dest49);
copyfile(fullfile(tmp49,'Bench49_ert_rtw','*.h'),dest49);
copyfile(fullfile(tmp49,'Bench49.slx'),dest49);
close_system(model49,0);disp('BENCH49 EXPORT OK');
