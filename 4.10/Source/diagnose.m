% Source files are read-only. Use the noise-free positions, attitude and inputs, Check parameter perturbation. 
base=fileparts(fileparts(mfilename('fullpath')));
src=fullfile(fileparts(base),'3and4','Paper3','PaperSimulationModel');
dst=fullfile(base,'Validation');
for tag=["circle","circle_0_5","circle_with_noise","circle_0_5_with_noise","sin","sin_with_noise"]
    a=load(fullfile(src,tag+".mat"),'out');
    meta=a.out.SimulationMetadata.ModelInfo;
    fprintf('%s model=%s checksum=%s\n',tag,meta.ModelName,mat2str(meta.ModelStructuralChecksum));
    b=struct;
    for post=["","_PID","_ADRC","_SMC"]
        for pre=["Theta","U","Omega"]
            key=pre+post;
            v=a.out.(key); y=squeeze(v.signals.values);t=v.time(:);
            if size(y,1)~=length(t),y=y';end
            if tag=="circle"||tag=="circle_0_5"
                b.(key)=y(1:120001,:);
            end
            if pre=="U"
                b.("u"+post)=[t(1:100:end),y(1:100:end,1)];
            end
        end
    end
    if isprop(a.out,'noise')
        v=a.out.noise;
        if isstruct(v)
            z=squeeze(v.signals.values);tt=v.time(:);disp(size(z));disp(size(tt));
            if size(z,1)==numel(tt)
                b.noise=[tt(1:10:end),z(1:10:end,1)];
            end
        end
    end
    save(fullfile(dst,"source_"+tag+".mat"),'-struct','b','-v7');clear a b
end