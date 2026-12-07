import numpy as np

points = set()

with open("inputs.txt") as file: 
    for line in file:
        line = line.strip('\n')
        arr = line.split(' ')
        if "between" in line: #D is between E and B
            points.add(arr[0])
            points.add(arr[3])
            points.add(arr[5])
        if "from" in line: # C is -91,+60 from D
            points.add(arr[0])
            points.add(arr[4])
        if "is at" in line: # A is at 10606,13707
            points.add(arr[0])

points.add('1')

n = len(points)
mapping = dict()

print("n = ", n)

ite = 0
for p in points:
    mapping[p] = ite
    ite += 1

Ax = np.zeros((n, n))
Ay = np.zeros((n, n))

y = np.zeros((n, 1))
y[n - 1] = 1

cnt_line = 0

with open("inputs.txt") as file: 
    for line in file:
        line = line.strip('\n')
        arr = line.split(' ')
        if "between" in line: #D is between E and B
            Ax[cnt_line][mapping[arr[0]]] = 2
            Ax[cnt_line][mapping[arr[3]]] = -1
            Ax[cnt_line][mapping[arr[5]]] = -1

            Ay[cnt_line][mapping[arr[0]]] = 2
            Ay[cnt_line][mapping[arr[3]]] = -1
            Ay[cnt_line][mapping[arr[5]]] = -1

        if "from" in line: # C is -91,+60 from D
            x = int(arr[2].split(',')[0])
            y = int(arr[2].split(',')[1])

            Ax[cnt_line][mapping[arr[0]]] = -1
            Ax[cnt_line][mapping[arr[4]]] = 1
            Ax[cnt_line][mapping['1']] = x

            Ay[cnt_line][mapping[arr[0]]] = -1
            Ay[cnt_line][mapping[arr[4]]] = 1
            Ay[cnt_line][mapping['1']] = y
            
            
        if "is at" in line: # A is at 10606,13707
            x = int(arr[3].split(',')[0])
            y = int(arr[3].split(',')[1])
            
            Ax[cnt_line][mapping[arr[0]]] = 1
            Ax[cnt_line][mapping['1']] = -x

            Ay[cnt_line][mapping[arr[0]]] = 1
            Ay[cnt_line][mapping['1']] = -y
            

        cnt_line += 1

Ax[n - 1][mapping['1']] = 1 
Ay[n - 1][mapping['1']] = 1 

y = np.zeros((n, 1))
y[n - 1] = 1

resx = np.linalg.pinv(Ax) @ y
resy = np.linalg.pinv(Ay) @ y

#print(x)
#print(resx[mapping['SHOVEL']])
#print(resy[mapping['SHOVEL']])

print(f"Solution: {round(resx[mapping['X']][0])},{round(resy[mapping['X']][0])}")


