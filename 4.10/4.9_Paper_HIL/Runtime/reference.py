"""Reference from the paper. Horizontal x/y and upward z in meters. Inspection follows qua.m."""
import math
import numpy as np

def reference(t, case):
    t = np.asarray(t, dtype=float)
    s = np.sin(.4*t)
    if case == "sin":
        return np.stack([s,s,s],axis=-1)
    if case == "circle":
        return np.stack([s,np.cos(.4*t),.1*t],axis=-1)
    if case != "inspection":
        raise ValueError(case)
    def smooth(start,end):
        u=np.clip((t-start)/(end-start),0,1)
        return u**3*(10-15*u+6*u*u)
    angle = math.pi*(1-smooth(20,25))
    x=45*smooth(5,20)+5*(1+np.cos(angle))+45*smooth(25,40)
    y=5*np.sin(angle)
    z=10*smooth(0,5)*(1-smooth(45,60))
    angle_start=math.atan2(100,50)
    angle_end=math.atan2(100,-50)
    a=angle_start+(angle_end-angle_start)*smooth(45,60)
    radius=math.hypot(100,50)
    return np.stack([np.where(t>=45,50+radius*np.cos(a),x),
                     np.where(t>=45,-100+radius*np.sin(a),y),z],axis=-1)
