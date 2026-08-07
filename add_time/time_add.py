import csv
import pathlib
directory = pathlib.Path(__file__).parent.resolve()
directory = str(directory)
no_time_file = input("Please type the name of your .csv without the '.csv' at the end\n")
recording_freq = input("Please enter the recording frequency of your setup as an integer\n")

timestep = 1 / int(recording_freq)

modlist = []


with open(directory + "\\data" + "\\" + no_time_file + ".csv","r") as f:
    csv_list = csv.reader(f)
    for line in csv_list:
        modlist.append(line)

modlist[0].append("Time")

current_time = 0

for lines in range(1,len(modlist)):
    modlist[lines].append(round(current_time,4))
    current_time += timestep

with open(directory + "\\data" + "\\" + no_time_file + "_with_time.csv","w") as target_file:
    writer = csv.writer(target_file)
    for lines in modlist:
        writer.writerow(lines)

