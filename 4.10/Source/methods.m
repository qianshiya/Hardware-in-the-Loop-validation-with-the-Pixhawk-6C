% Verify the methodology separately, Use the original model, original solver and init parameters, Do not overwrite SLX. 
base410=fileparts(fileparts(mfilename('fullpath')));
src410=fullfile(fileparts(base410),'3and4','Paper3','PaperSimulationModel');
src46=fullfile(fileparts(base410),'4.6','04_Model_and_Source');
dst410=fullfile(base410,'Supplement');
addpath('D:/Study/skills/tools/ADRC-Toolbox');addpath(genpath('D:/Study/skills/tools/FOMCON-matlab'));
temp410=tempname;mkdir(temp410);cd(temp410);
Simulink.fileGenControl('set','CacheFolder',temp410,'CodeGenFolder',temp410,'createDir',true);
for m410=["levant_pro_test","Ablation_Study","author_circle"]
    if m410=="author_circle", srcm=src46;else,srcm=src410;end
    copyfile(fullfile(srcm,m410+".slx"),fullfile(temp410,m410+".slx"));
    load_system(m410);
    run(fullfile(src46,'init.m'));
    disp(m410);disp(get_param(m410,'Solver'));disp(get_param(m410,'StopTime'));
    if m410=="author_circle"
        trials=[0.8 0.6 0.4 0.2]; dur=100;keys="Omega_error";
    elseif m410=="Ablation_Study"
        trials=.8;dur=10;keys=["Omega_error","Omega_error_noF"];
    else
        trials=.8;dur=3;keys="e";
    end
    for mu410=trials
        mu_W=mu410;mu_Theta=mu410;mu=mu410;error=0;
        try
            rr410=sim(m410,'StopTime',num2str(dur),'ReturnWorkspaceOutputs','on');
            result=struct;
            for key=keys
                y410=rr410.get(key);
                result.(key)=[y410.time(:),squeeze(y410.signals.values)];
            end
            save(fullfile(dst410,m410+"_"+round(10*mu410)+".mat"),'-struct','result','-v7');
            fprintf('PASS %s mu %.1f N=%d\n',m410,mu410,size(result.(key),1));
            clear result rr410 y410
        catch ex
            fprintf('FAILED %s %s\n',m410,getReport(ex,'extended','hyperlinks','off'));
        end
    end
    close_system(m410,0);
end