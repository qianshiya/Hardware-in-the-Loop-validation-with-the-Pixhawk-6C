% VerifyInspection_Noisydivergence. Preserve all discrete sample times, Halve only the continuous solver step. 
base410=fileparts(fileparts(mfilename('fullpath')));
src410=fullfile(fileparts(base410),'4.6','04_Model_and_Source');
dst410=fullfile(base410,'Supplement');
addpath(src410);addpath('D:/Study/skills/tools/ADRC-Toolbox');addpath(genpath('D:/Study/skills/tools/FOMCON-matlab'));
tmp410=tempname;mkdir(tmp410);cd(tmp410);
Simulink.fileGenControl('set','CacheFolder',tmp410,'CodeGenFolder',tmp410,'createDir',true);
run(fullfile(src410,'init.m'));
name410='author_inspection_noise';load_system(name410);
r410=sim(name410,'StopTime','60','FixedStep','0.00005','ReturnWorkspaceOutputs','on');
s410=struct; s410.t=r410.Omega.time(:);
for k410=["Omega","Omega_PID","Omega_SMC","Omega_ADRC"]
    v410=r410.get(k410);s410.(k410)=squeeze(v410.signals.values);
end
assert(numel(s410.t)==1200001);
save(fullfile(dst410,'missionHalf.mat'),'-struct','s410','-v7');
fprintf('PASS inspection half step %d\n',numel(s410.t));
close_system(name410,0);