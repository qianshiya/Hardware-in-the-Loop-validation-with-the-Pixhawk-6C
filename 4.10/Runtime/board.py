"""Pixhawk 6C and CopterSim bench. Requires a disarmed HITL configured board."""
import argparse
import csv
import ctypes as ct
import datetime
import hashlib
import json
import math
import mmap
import os
from pathlib import Path
import re
import statistics
import struct
import subprocess
import sys
import time
import uuid

os.environ["MAVLINK20"]="1"
from pymavlink import mavutil
from serial.tools import list_ports

HERE=Path(__file__).resolve().parent


class Board:
    def __init__(self):
        boards=[p for p in list_ports.comports() if (p.vid,p.pid)==(0x3185,0x0038)]
        if len(boards)!=1: raise RuntimeError("Connect one Pixhawk 6C by USB and close other applications using its serial port.")
        self.port=boards[0].device
        self.link=mavutil.mavlink_connection(self.port,baud=921600,source_system=252)
        self.next_hb=0.
        try:
            for _ in range(14):
                self.heartbeat()
                m=self.link.recv_match(type="HEARTBEAT",blocking=True,timeout=.5)
                if m and m.autopilot==12 and m.get_srcComponent()==1:
                    if m.type!=2 or m.base_mode&128 or not m.base_mode&32:
                        raise RuntimeError("The flight controller must be disarmed and in quadrotor HITL mode.")
                    self.sysid=m.get_srcSystem()
                    return
            raise RuntimeError("No flight controller heartbeat received.")
        except Exception:
            self.link.close()
            raise

    def heartbeat(self):
        if time.monotonic()>=self.next_hb:
            self.link.mav.heartbeat_send(6,8,0,0,4)
            self.next_hb=time.monotonic()+.5

    def command(self,cmd,marker,timeout=8):
        buf=(cmd+"\n").encode("ascii")
        for i in range(0,len(buf),70):
            part=buf[i:i+70]
            self.link.mav.serial_control_send(10,6,0,0,len(part),list(part.ljust(70,b"\0")))
        data=bytearray();end=time.monotonic()+timeout
        while time.monotonic()<end:
            self.heartbeat()
            m=self.link.recv_match(blocking=True,timeout=.04)
            if m is None or m.get_srcSystem()!=self.sysid or m.get_srcComponent()!=1:continue
            if m.get_type()=="HEARTBEAT" and (m.base_mode&128 or not m.base_mode&32):
                raise RuntimeError("The flight controller is no longer in disarmed HITL mode.")
            if m.get_type()!="SERIAL_CONTROL": continue
            data.extend(m.data[:m.count])
            if b"P410ERR " in data or b"P49ERR " in data or b"command not found" in data:
                raise RuntimeError(data.decode(errors="replace"))
            if re.search(marker,data):return data.decode(errors="replace")
        raise TimeoutError(cmd[:25]+" Response timed out: "+data[-240:].decode(errors="replace"))

    def close(self):
        try:self.link.mav.serial_control_send(10,0,0,0,0,[0]*70)
        finally:self.link.close()


def toolchain(path):
    options=[path,os.environ.get("PSP_PATH"),Path(sys.executable).parent.parent,"E:/Drone/PX4PSP","D:/PX4PSP","C:/PX4PSP"]
    for opt in options:
        if opt and (Path(opt)/"CopterSim/CopterSim.exe").is_file():return Path(opt).resolve()
    raise RuntimeError("Use --rfly to specify the RflySim installation folder containing CopterSim.")


