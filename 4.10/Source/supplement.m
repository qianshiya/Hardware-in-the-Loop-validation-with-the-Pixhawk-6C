% Supplement. Temporary workspace onlyRuntime, Save all integration steps per branch, Original SLX Do not write back. 
base410=fileparts(fileparts(mfilename('fullpath')));
src410=fullfile(fileparts(base410),'4.6','04_Model_and_Source');
original410=fullfile(fileparts(base410),'3and4','Paper3','PaperSimulationModel');
dst410=fullfile(base410,'Supplement');
addpath(src410);addpath('D:/Study/skills/tools/ADRC-Toolbox');addpath(genpath('D:/Study/skills/tools/FOMCON-matlab'));
temp410=tempname;mkdir(temp410);cd(temp410);
Simulink.fileGenControl('set','CacheFolder',temp410,'CodeGenFolder',temp410,'createDir',true);
tmp410=load(fullfile(original410,'error.mat'),'out');
t=tmp410.out.e.time(:);e=squeeze(tmp410.out.e.signals.values);
save(fullfile(dst410,'DPD.mat'),'t','e','-v7');
tmp410=load(fullfile(original410,'circle_dif_mu.mat'),'out');
s410=struct;
for k410=["Omega_error_0_2","Omega_error_0_4","Omega_error_0_6","Omega_error_0_8"]
    v410=tmp410.out.(k410);
    s410.(k410)=[v410.time(:),squeeze(v410.signals.values)];
end
save(fullfile(dst410,'mu.mat'),'-struct','s410','-v7');clear s410 tmp410
for ax410=["x","y","z"]
    h410=openfig(fullfile(original410,'sin_'+ax410+'_error_noF.fig'),'invisible');
    lines410=findobj(h410,'Type','line'); a410=struct;
    for j410=1:numel(lines410)
        l410=lines410(j410);key410="line"+j410;
        a410.(key410)=[l410.XData(:) l410.YData(:)];
        fprintf('NoF %s %s %s %d T=%g\n',ax410,key410,l410.DisplayName,numel(l410.XData),l410.XData(end));
    end
    save(fullfile(dst410,'noF_'+ax410+'.mat'),'-struct','a410','-v7');close(h410);
end
run(fullfile(src410,'init.m'));
cases410=["sin","sin_noise","inspection","inspection_noise","circle","circle","circle_noise","circle_noise"];
tags410=["sin","sin_noise","mission","missionNoise","circle","circle50","circleNoise","circleNoise50"];
for i410=1:numel(cases410)
    tag410=tags410(i410);
    name410="author_"+cases410(i410);power_mu=5;error=0.5*any(i410==[6 8]);
    dur410=100;
    if i410==3||i410==4,dur410=70;end
    load_system(name410);
    if i410<=2
        dur410=12;power_mu=6;
        % Restore the disturbance path verified against the original sine response. 
        p410=get_param(name410+"/Goto2",'PortHandles');
        ln410=get_param(p410.Inport,'Line');
        assert(strcmp(getfullname(get_param(ln410,'SrcBlockHandle')),name410+"/zero"));
        delete_line(ln410);u410=get_param(name410+"/Subsystem2",'PortHandles');
        add_line(name410,u410.Outport(1),p410.Inport,'autorouting','on');
    end
    fprintf('START native %s duration %d mu %d perturbation %g\n',tag410,dur410,power_mu,error);
    res410=sim(name410,'StopTime',num2str(dur410),'ReturnWorkspaceOutputs','on');
    s410=struct; s410.t=res410.Omega.time(:);
    assert(numel(s410.t)==dur410*10000+1);
    for k410=["Omega","Omega_PID","Omega_ADRC","Omega_SMC","U","U_PID","U_ADRC","U_SMC"]
        v410=res410.get(k410);y410=squeeze(v410.signals.values);
        if size(y410,1)~=numel(s410.t),y410=y410.';end
        assert(all(isfinite(y410),'all'));s410.(k410)=y410;
    end
    save(fullfile(dst410,tag410+".mat"),'-struct','s410','-v7');
    fprintf('PASS native %s\n',tag410);clear res410 s410 v410 y410;close_system(name410,0);
end