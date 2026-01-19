import matplotlib.pyplot as plt
import numpy as np

def main():
    bytes_per_row = 4*32
    

    with open("build/dump.txt") as f:
        content = f.read()
    
    print(len(content))
    print(len(content)//(bytes_per_row*8), "*", bytes_per_row*8, "=", (len(content)//(bytes_per_row*8)) * bytes_per_row*8) 
    image = np.zeros((len(content)//(bytes_per_row*8), bytes_per_row*8), dtype = np.uint8)
        
    y = 0
    x = 0
    for i in range(len(content)): 
        image[i//(bytes_per_row*8)][i%(bytes_per_row*8)] = int(content[i])
    
    plt.figure()
    plt.imshow(image, cmap = 'gray', vmin = 0, vmax = 1)
    plt.show()

    
    l = np.zeros(1 << 14)
    with open("build/dumpList.txt") as f:
        try:
            i = 0
            while(True):
                l[i] = int(f.readline())
                i += 1
        except:
            pass
        finally:
            f.close()

    
    counts = dict()
    for i in range(len(l)):
        if l[i] in counts:
            counts[l[i]] = counts[l[i]] + 1
        else:
            counts[l[i]] = 1

    x = np.zeros(len(counts), dtype = np.uint32)
    y = np.zeros(len(counts), dtype = np.uint32)
    i = 0 
    for k in counts:
        x[i] = k
        y[i] = counts[k]    
        i += 1
    
    plt.figure()
    plt.xlim(0, 4294967295)
    plt.plot(x, y, 'o', markersize = 0.1)
    plt.show()
    
    counts = dict()
    for j in range(len(l)):
        t = l[j]%1024
        if t in counts:
            counts[t] = counts[t] + 1
        else:
            counts[t] = 0
   
    x = np.zeros(len(counts), dtype = np.uint32)
    y = np.zeros(len(counts), dtype = np.uint32)
    i = 0 
    for k in counts:
        x[i] = k
        y[i] = counts[k]    
        i += 1
    
    plt.figure()
    plt.xlim(0, 1023)
    plt.plot(x, y, 'o', markersize = 1)
    plt.show()



main()
