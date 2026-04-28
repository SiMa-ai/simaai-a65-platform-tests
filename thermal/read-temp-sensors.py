#!/usr/bin/python3
"""
@file read-temp-sensors.py
@brief Read all temp sensors of Modalix using the hwmon interface

@desc This program reads all temp sensors of modalix exported via hwmon
interface. The polling interval, output file(CSV) name, and the set of
sensors can be specified in cmdline.

"""

import os
import sys
import time
import datetime
import getopt

VERSION = "1.0"
mla_files = [ 2, 3, 4, 8, 9, 10, 11 ]
top_files = [ 7, 14]
apu_files = [ 5, 12]
ch_files = [ 1 ]
cvu_files = [ 6, 13 ]
board_files = [ 0, 1 ]

#dir_path0 = os.path.expanduser("~/tmp/sys/class/hwmon/hwmon0")
#dir_path_thermal = os.path.expanduser("~/tmp/sys/class/thermal/thermal_zone")

dir_path0 = os.path.expanduser("/sys/class/hwmon/hwmon0")
dir_path_thermal = os.path.expanduser("/sys/class/thermal/thermal_zone")

interval_sec = 1
output_filename = "output.csv"

"""
@func _read_sensor_data
@brief Read sensor data (raw)
@param Opened(for read) file handle
"""

def thzone_files_open(in_arr, dpath):
    fharr = []
    for idx,item in enumerate(in_arr):
        fname = dpath + str(idx) + "/temp"
        try:
            fh = open(fname, "r")
            fharr.append(fh)
        except FileNotFoundError:
            print("File: ", fname, " Not found")
        except PermissionError:
            print("File: ", fname, " No permission to read")
        except Exception as e:
            print(f"An exception occurred: {e}")
    return fharr

def hwmon_files_open(in_arr, dpath):
    fharr = []
    for idx,item in enumerate(in_arr):
        fname = dpath + "/" + "temp" + str(item) + "_input"
        try:
            fh = open(fname, "r")
            fharr.append(fh)
        except FileNotFoundError:
            print("File: ", fname, " Not found")
        except PermissionError:
            print("File: ", fname, " No permission to read")
        except Exception as e:
            print(f"An exception occurred: {e}")
    return fharr

def read_deg_from_sensors(fharr):
    ret_arr = []
    for idx,fh in enumerate(fharr):
        deg_milli = fh.read()
        fh.seek(0)
        ret_arr.append(int(deg_milli))
    return ret_arr

mla_fharr = hwmon_files_open(mla_files, dir_path0)
top_fharr = hwmon_files_open(top_files, dir_path0)
apu_fharr = hwmon_files_open(apu_files, dir_path0)
ch_fharr = hwmon_files_open(ch_files, dir_path0)
cvu_fharr = hwmon_files_open(cvu_files, dir_path0)
board_fharr = thzone_files_open(board_files, dir_path_thermal)

def log_all_sensors(outfh, ts):
    deg_arr = read_deg_from_sensors(mla_fharr)
    for t in deg_arr:
        print(t, ", ", end="", file=outfh)
    deg_arr = read_deg_from_sensors(top_fharr)
    for t in deg_arr:
        print(t, ", ", end="", file=outfh)
    deg_arr = read_deg_from_sensors(apu_fharr)
    for t in deg_arr:
        print(t, ", ", end="", file=outfh)
    deg_arr = read_deg_from_sensors(ch_fharr)
    for t in deg_arr:
        print(t, ", ", end="", file=outfh)
    deg_arr = read_deg_from_sensors(cvu_fharr)
    for t in deg_arr:
        print(t, ", ", end="", file=outfh)
    deg_arr = read_deg_from_sensors(board_fharr)
    for t in deg_arr:
        print(t, ", ", end="", file=outfh)

    print(ts, file=outfh)
    outfh.flush()

def print_line_header(outfh):
    for idx,item in enumerate(mla_files):
        print("MLA" + str(idx), "(" + str(item) + ")" + ", ", file=outfh, end="")
    for idx,item in enumerate(top_files):
        print("TOP" + str(idx), "(" + str(item) + ")" + ", ", file=outfh, end="")
    for idx,item in enumerate(apu_files):
        print("APU" + str(idx), "(" + str(item) + ")" + ", ", file=outfh, end="")
    for idx,item in enumerate(ch_files):
        print("CH" + str(idx), "(" + str(item) + ")" + ", ", file=outfh, end="")
    for idx,item in enumerate(cvu_files):
        print("CVU" + str(idx), "(" + str(item) + ")" + ", ", file=outfh, end="")
    for idx,item in enumerate(board_files):
        print("BOARD" + str(idx), "(" + str(item) + ")" + ", ", file=outfh, end="")
    print("TIMESTAMP", file=outfh)
    outfh.flush()

def usage():
    help_str = '''
-h, --help: print this help message and exit
-o, --output: output file name
-i, --interval: interval between two reads (in seconds)
'''
    print(help_str)


def main():
    global output_filename, interval_sec

    try:
        opts, args = getopt.getopt(sys.argv[1:], "ho:i:",
                ["help", "output=", "interval="])
    except getopt.GetoptError as err:
        # print help information and exit:
        print(err)  # will print something like "option -a not recognized"
        usage()
        sys.exit(2)
    for o, a in opts:
        if o in ("-h", "--help"):
            usage()
            sys.exit()
        elif  o in ("-o", "--output"):
            output_filename = a
        elif o in ("-i", "--interval"):
            interval_sec = int(a)
    output_fh = open(os.path.expanduser(output_filename), "w")
    print_line_header(output_fh)
    print("Starting temperature reading from sensors")
    print("interval(sec): ", interval_sec, "output file: ", output_filename)
    while (True):
        ts = time.time()
        dt = datetime.datetime.fromtimestamp(ts).strftime('%Y-%m-%d %H:%M:%S')
        log_all_sensors(output_fh, dt)
        time.sleep(interval_sec)

if __name__ == "__main__":
    main()
