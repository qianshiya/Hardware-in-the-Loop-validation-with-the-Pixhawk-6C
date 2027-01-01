% Reload the original SimulationOutput, Never feed archived results into the bench. 
base=fileparts(fileparts(mfilename('fullpath')));
src=fullfile(fileparts(base),'3and4','Paper3','PaperSimulationModel');
dst=fullfile(base,'Author_Data');
fp=fopen(fullfile(dst,'archive.csv'),'w');
fprintf(fp,'mode,controller,seconds,N,peak,RMSE,MAE,SteadyMAE,ISE,IAE,RMSE_integral\n');
names=["circle","circle_0_5","circle_with_noise","circle_0_5_with_noise","sin","sin_with_noise"];
keys=["Omega","Omega_PID","Omega_ADRC","Omega_SMC"];
for id=1:numel(names)
    tag=names(id); tmp=load(fullfile(src,tag+".mat"),'out');
    disp(tag);disp(tmp.out.who)
    a=struct;
    for k=1:4
      v=tmp.out.(keys(k));t=v.time(:);xyz=squeeze(v.signals.values);
      if size(xyz,1)~=length(t),xyz=xyz';end
      fprintf('%s %d %.8f %.8f\n',keys(k),length(t),t(1),t(end));
      assert(max(abs(t-(0:length(t)-1)'/10000))<1e-8)
      idx=1:500:length(t);
      a.(keys(k))=[t(idx),xyz(idx,:)];
      if id<=4, ref=[sin(.4*t),cos(.4*t),.1*t];else,ref=repmat(sin(.4*t),1,3);end
      e=vecnorm(xyz-ref,2,2);
      for T=unique([12,min(t(end),100)])
          n=round(T*10000)+1;q=e(1:n);
          ise=trapz(t(1:n),q.^2);iae=trapz(t(1:n),q);
          fprintf(fp,'%d,%d,%g,%d,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g\n',id-1,k-1,T,n,max(q),sqrt(mean(q.^2)),mean(q),mean(q(end-round(n*.1)+1:end)),ise,iae,sqrt(ise/T));
      end
    end
    save(fullfile(dst,tag+".mat"),'-struct','a','-v7');
    if id==2
       try,disp(tmp.out.SimulationMetadata.ModelInfo);disp(tmp.out.SimulationMetadata.UserString);catch,end
    end
    clear tmp a xyz
end
fclose(fp);
for f=["circle_dif_mu","error"]
  q=load(fullfile(src,f+".mat"));disp(f);disp(fieldnames(q));if isfield(q,'out'),disp(q.out.who);end
end