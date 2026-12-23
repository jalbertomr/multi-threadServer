# Simple Web Server and Web Client

A server that return the file content requested by the client
references: https://www.rfc-editor.org/info/rfc793/#section-1.1
            https://github.com/torvalds/linux/blob/master/net/socket.c


## To Build the project
```
make clean
make
```
## To run the server

optional parameter delay just for stress test

```
$./bin/multiThreadserver [useconds delay after accept connection]
or
$./bin/singleThreadserver [useconds delay after accept connection]
```
## To run the client
```
$./client SERVER_IP 1.txt
```
## To Monitor the processes
```
$ps aux | grep "\./singleThreadserver"
```
Then get the \<PID\>

see their file descriptors
```
$sudo lsof -p <PID>
lsof: WARNING: can't stat() fuse.portal file system /run/user/1000/doc
      Output information may be incomplete.
lsof: WARNING: can't stat() fuse.gvfsd-fuse file system /run/user/1000/gvfs
      Output information may be incomplete.
COMMAND   PID USER  FD   TYPE DEVICE SIZE/OFF    NODE NAME
server  21783 root cwd    DIR    8,3     4096 1189204 /home/bext/workspaceC/labC/NetworkProgramming/multi-threadServer
server  21783 root rtd    DIR    8,3     4096       2 /
server  21783 root txt    REG    8,3    22176 1181891 /home/bext/workspaceC/labC/NetworkProgramming/multi-threadServer/server
server  21783 root mem    REG    8,3  2190608  394812 /usr/lib/x86_64-linux-gnu/libc.so.6
server  21783 root mem    REG    8,3   254864  394809 /usr/lib/x86_64-linux-gnu/ld-linux-x86-64.so.2
server  21783 root   0u   CHR  136,3      0t0       6 /dev/pts/3
server  21783 root   1u   CHR  136,3      0t0       6 /dev/pts/3
server  21783 root   2u   CHR  136,3      0t0       6 /dev/pts/3
server  21783 root   3u  IPv4  97236      0t0     TCP *:http (LISTEN)
```
# To Continuous monitoring connections

ss another utility to investigate sockets
reference: man ss

```
watch -n 2 'ss -tunapo' 
Netid State     Recv-Q Send-Q                     Local Address:Port                             Peer Address:Port Process                                                                 
udp   UNCONN    0      0                                0.0.0.0:53                                    0.0.0.0:*                                                                            
udp   ESTAB     0      0                   192.168.100.16%wlan0:68                              192.168.100.1:67                                                                           
udp   UNCONN    0      0                              127.0.0.1:323                                   0.0.0.0:*                                                                            
udp   UNCONN    0      0                                0.0.0.0:4500                                  0.0.0.0:*                                                                            
udp   UNCONN    0      0                                0.0.0.0:500                                   0.0.0.0:*                                                                            
udp   UNCONN    0      0                            224.0.0.251:5353                                  0.0.0.0:*     users:(("brave",pid=13355,fd=206))                                     
udp   UNCONN    0      0                                   [::]:53                                       [::]:*                                                                            
udp   UNCONN    0      0                                  [::1]:323                                      [::]:*                                                                            
udp   UNCONN    0      0                                   [::]:4500                                     [::]:*                                                                            
udp   UNCONN    0      0                                   [::]:500                                      [::]:*                                                                            
udp   UNCONN    0      0      [fe80::cf63:1c95:c75d:bcd6]%wlan0:546                                      [::]:*                                                                            
tcp   LISTEN    0      511                            127.0.0.1:38355                                 0.0.0.0:*     users:(("code",pid=2903,fd=48))                                        
tcp   LISTEN    0      4096                           127.0.0.1:631                                   0.0.0.0:*                                                                            
tcp   LISTEN    0      128                              0.0.0.0:22                                    0.0.0.0:*                                                                            
tcp   LISTEN    0      32                               0.0.0.0:53                                    0.0.0.0:*                                                                            
tcp   LISTEN    0      1                              127.0.0.1:4101                                  0.0.0.0:*                                                                            
tcp   LISTEN    0      1                                0.0.0.0:8989                                  0.0.0.0:*     users:(("multiThreadServ",pid=31857,fd=3))                             
tcp   ESTAB     0      0                         192.168.100.16:48810                           140.82.113.26:443   users:(("brave",pid=13397,fd=23))          timer:(keepalive,32sec,0)   
tcp   ESTAB     0      0                         192.168.100.16:56306                            40.71.11.167:443   users:(("code",pid=2819,fd=29))            timer:(keepalive,9.732sec,0)
tcp   ESTAB     0      0                         192.168.100.16:58702                             20.42.65.92:443   users:(("code",pid=2819,fd=22))            timer:(keepalive,12sec,0)   
tcp   TIME-WAIT 0      0                              127.0.0.1:8989                                127.0.0.1:40942                                            timer:(timewait,56sec,0)    
tcp   TIME-WAIT 0      0                              127.0.0.1:8989                                127.0.0.1:40930                                            timer:(timewait,55sec,0)    
tcp   TIME-WAIT 0      0                              127.0.0.1:8989                                127.0.0.1:40928                                            timer:(timewait,55sec,0)    
tcp   LISTEN    0      1                                  [::1]:4101                                     [::]:*                                                                            
tcp   LISTEN    0      4096                               [::1]:631                                      [::]:*                                                                            
tcp   LISTEN    0      128                                 [::]:22                                       [::]:*                                                                            
tcp   LISTEN    0      32                                  [::]:53                                       [::]:*                                                                            
tcp   ESTAB     0      0                [2806:2f0:5160:fa94::3]:52354 [2600:9000:25ee:d000:12:bd7a:5b00:93a1]:443   users:(("brave",pid=13397,fd=30))          timer:(keepalive,30sec,0)   
tcp   ESTAB     0      0                [2806:2f0:5160:fa94::3]:55260                  [2603:1020:104:7::101]:443   users:(("code",pid=2819,fd=26))            timer:(keepalive,9.776sec,0)

OR 

watch -n 1 'ss -tunapo sport = :8989'

Netid State     Recv-Q Send-Q Local Address:Port Peer Address:Port Process                                                             
tcp   LISTEN    0      1            0.0.0.0:8989      0.0.0.0:*     users:(("multiThreadServ",pid=31857,fd=3))                         
tcp   TIME-WAIT 0      0          127.0.0.1:8989    127.0.0.1:47500                                            timer:(timewait,31sec,0)
tcp   TIME-WAIT 0      0          127.0.0.1:8989    127.0.0.1:47484                                            timer:(timewait,30sec,0)
tcp   TIME-WAIT 0      0          127.0.0.1:8989    127.0.0.1:53740                                            timer:(timewait,57sec,0)
tcp   TIME-WAIT 0      0          127.0.0.1:8989    127.0.0.1:53734                                            timer:(timewait,56sec,0)
tcp   TIME-WAIT 0      0          127.0.0.1:8989    127.0.0.1:53748                                            timer:(timewait,57sec,0)
tcp   TIME-WAIT 0      0          127.0.0.1:8989    127.0.0.1:47474                                            timer:(timewait,30sec,0)

```
To Count the number of connections filtering port 8989

watch -n 1 'ss -a sport = :8989 | grep 8989 | wl -l'




```
cat /proc/<PID>/net/tcp

sl  local_address rem_address   st tx_queue rx_queue tr tm->when retrnsmt   uid  timeout inode                                                     
0: 0100007F:A955 00000000:0000 0A 00000000:00000000 00:00000000 00000000  1000        0 61495 1 0000000000000000 100 0 0 10                    
1: 00000000:231D 00000000:0000 0A 00000000:00000000 00:00000000 00000000  1000        0 1589886 1 0000000000000000 100 0 0 10 0                   
2: 3600007F:0035 00000000:0000 0A 00000000:00000000 00:00000000 00000000   989        0 16720 1 0000000000000000 100 0 0 10 5                     
3: 0100007F:0277 00000000:0000 0A 00000000:00000000 00:00000000 00000000     0        0 1375162 1 0000000000000000 100 0 0 10 0                   
4: 0100007F:84EB 00000000:0000 0A 00000000:00000000 00:00000000 00000000  1000        0 59647 1 0000000000000000 100 0 0 10 0                     
5: 3500007F:0035 00000000:0000 0A 00000000:00000000 00:00000000 00000000   989        0 16718 1 0000000000000000 100 0 0 10 5                     
6: 0964A8C0:DA0E 1A72528C:01BB 01 00000000:00000000 02:00000046 00000000  1000        0 1645210 2 0000000000000000 26 4 31 2 2                    
```

```
cat /proc/<PID>/net/protocols
protocol  size sockets  memory press maxhdr  slab module     cl co di ac io in de sh ss gs se re bi br ha uh gp em
RFCOMM     896      0      -1   NI       0   no   rfcomm      n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n
QIPCRTR    832      0      -1   NI       0   yes  qrtr        n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n
ALG        840      0      -1   NI       0   no   af_alg      n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n
BNEP       864      0      -1   NI       0   no   bnep        n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n
SCO        904      0      -1   NI       0   no   bluetooth   n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n
L2CAP      888      0      -1   NI       0   no   bluetooth   n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n
HCI        944      0      -1   NI       0   no   bluetooth   n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n
PACKET    1664      3      -1   NI       0   no   kernel      n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n
MPTCPv6   2144      0     126   no       0   yes  kernel      y  y  y  n  y  y  y  y  y  y  y  y  n  n  y  y  y  n
PINGv6    1408      0      -1   NI       0   yes  kernel      y  y  y  n  n  y  n  n  y  y  y  y  y  y  n  y  y  n
RAWv6     1408      1      -1   NI       0   yes  kernel      y  y  y  n  y  y  y  n  y  y  y  y  y  y  y  y  n  n
UDPLITEv6 1472      0    1310   NI       0   yes  kernel      y  y  y  n  y  y  y  n  y  y  y  y  n  n  y  y  y  n
UDPv6     1472      7    1310   NI       0   yes  kernel      y  y  y  n  y  y  y  n  y  y  y  y  n  n  y  y  y  n
TCPv6     2560      1     126   no     320   yes  kernel      y  y  y  y  y  y  y  y  y  y  y  y  n  y  y  y  y  y
XDP       1088      0      -1   NI       0   no   kernel      n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n
UNIX-STREAM 1152   1045      -1   NI       0   yes  kernel      y  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n
UNIX      1152     90      -1   NI       0   yes  kernel      y  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n
UDP-Lite  1344      0    1310   NI       0   yes  kernel      y  y  y  n  y  y  y  n  y  y  y  y  n  n  y  y  y  n
MPTCP     2016      0     126   no       0   yes  kernel      y  y  y  n  y  y  y  y  y  y  y  y  n  n  y  y  y  n
PING      1056      0      -1   NI       0   yes  kernel      y  y  y  n  n  y  n  n  y  y  y  y  y  y  n  y  y  n
RAW       1216      0      -1   NI       0   yes  kernel      y  y  y  n  y  y  y  n  y  y  y  y  y  y  y  y  n  n
UDP       1344     13    1310   NI       0   yes  kernel      y  y  y  n  y  y  y  n  y  y  y  y  n  n  y  y  y  n
TCP       2432      8     126   no     320   yes  kernel      y  y  y  y  y  y  y  y  y  y  y  y  n  y  y  y  y  y
MCTP       872      0      -1   NI       0   no   kernel      y  n  n  n  n  y  n  n  n  n  n  n  n  n  y  y  n  n
NETLINK   1120     73      -1   NI       0   no   kernel      n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n  n
```

```
cat /proc/<PID>/net/sockstat

sockets: used 1275
TCP: inuse 9 orphan 0 tw 0 alloc 10 mem 127
UDP: inuse 13 mem 1310
UDPLITE: inuse 0
RAW: inuse 0
FRAG: inuse 0 memory 0
```

# To monitor the traffic just localhost 
```
 sudo iftop -i lo
```
# Checking active sockets
```
 ss -tupn

bext@bext-G3-3779:~$ ss -tupn
Netid   State    Recv-Q    Send-Q                                  Local Address:Port                 Peer Address:Port   Process                                
udp     ESTAB    0         0                                  192.168.100.9%wlo1:68                  192.168.100.1:67                                            
tcp     ESTAB    0         0                                       192.168.100.9:58082               20.184.175.10:443     users:(("code",pid=30604,fd=26))      
tcp     ESTAB    0         0                                       192.168.100.9:52560              138.91.182.224:443     users:(("code",pid=30604,fd=28))      
tcp     ESTAB    0         0                                       192.168.100.9:50214               34.107.243.93:443     users:(("firefox",pid=36738,fd=50))   
u
tcp     ESTAB    0         0            [2806:2f0:5160:fa94:7e30:6369:b405:21fb]:57892       [2603:1061:14:105::1]:443     users:(("code",pid=30604,fd=27)) 
```

Filter with port 8989

```
~$ ss -ao sport = :8989
Netid     State         Recv-Q     Send-Q          Local Address:Port             Peer Address:Port                                    
tcp       LISTEN        0          1                     0.0.0.0:8989                  0.0.0.0:*                                       
tcp       TIME-WAIT     0          0              192.168.100.16:8989           192.168.100.15:43110      timer:(timewait,59sec,0)     
tcp       TIME-WAIT     0          0              192.168.100.16:8989           192.168.100.15:46132      timer:(timewait,59sec,0)     
tcp       TIME-WAIT     0          0              192.168.100.16:8989           192.168.100.15:42688      timer:(timewait,59sec,0)     
tcp       TIME-WAIT     0          0              192.168.100.16:8989           192.168.100.15:33322      timer:(timewait,10sec,0)     
tcp       TIME-WAIT     0          0              192.168.100.16:8989           192.168.100.15:46180      timer:(timewait,59sec,0)     
tcp       TIME-WAIT     0          0              192.168.100.16:8989           192.168.100.15:45724      timer:(timewait,59sec,0)     
tcp       TIME-WAIT     0          0              192.168.100.16:8989           192.168.100.15:42734      timer:(timewait,59sec,0)     
tcp       TIME-WAIT     0          0              192.168.100.16:8989           192.168.100.15:43768      timer:(timewait,59sec,0)     
tcp       TIME-WAIT     0          0              192.168.100.16:8989           192.168.100.15:43456      timer:(timewait,59sec,0)     
tcp       TIME-WAIT     0          0              192.168.100.16:8989           192.168.100.15:44128      timer:(timewait,59sec,0)     
tcp       TIME-WAIT     0          0              192.168.100.16:8989           192.168.100.15:43480      timer:(timewait,59sec,0)     
tcp       TIME-WAIT     0          0              192.168.100.16:8989           192.168.100.15:45690      timer:(timewait,59sec,0)     
tcp       TIME-WAIT     0          0              192.168.100.16:8989           192.168.100.15:45124      timer:(timewait,59sec,0)     
```

#To count the sockets active for the filtered port 8989

```
~$ ss -a sport = :8989 | grep 8989 | wc -l
23
```

# To Monitor the Threads of a process

```
ps -o nlwp= -p <PID>
```   
or
```
ps -T -p <PID>
```   
or
```
grep '^Threads:' /proc/<PID>/status
```
or
```
top -H -p <PID>
```
or
```
watch -n 1 ps -o thcount= -p <PID>
```

## View Current limits
```
ulimit -n         //show the current soft limit
ulimit -Hn        //show the hard limit, maximim ceiling you can reach without root access
ulimit -Sn        //show the soft limit, what the kernel enforces by default
```
# Configuring Limits in Limits.conf
```
/etc/security/limits.conf
hard nofile 65535
soft nofile 65536
```

# configuring server for max connections

int listen(int sockfd, int backlog) which is in lib.c, uses backlog to configure the max connections
but if is less than /proc/sys/net/core/somaxconn, the kernel takes the greater, by default is 4096.
To change the /proc/sys/net/core/somaxconn then


```
cat /proc/sys/net/core/somaxconn
4096  
```

```
sudo sysctl -w net.core.somaxconn=1024   
```

```
echo "net.core.somaxconn = 1024" | sudo tee -a /etc/sysctl.conf
sudo sysctl -p   
```

# To Monitor at Data Link Layer (Layer 2)

ip suite for interface statistics and neighbor discovery
ethtool for physical link diagnostic
tcpdump for packet inspection

## Interface Statistic Errors

```
ip -s link show <interface>

ip -s link show lo
1: lo: <LOOPBACK,UP,LOWER_UP> mtu 65536 qdisc noqueue state UNKNOWN mode DEFAULT group default qlen 1000
    link/loopback 00:00:00:00:00:00 brd 00:00:00:00:00:00
    RX:  bytes packets errors dropped  missed   mcast           
          2592      32      0       0       0       0 
    TX:  bytes packets errors dropped carrier collsns           
          2592      32      0       0       0       0 
          
For detailed protocol-specific error
          
ip -s -s link show dev lo
1: lo: <LOOPBACK,UP,LOWER_UP> mtu 65536 qdisc noqueue state UNKNOWN mode DEFAULT group default qlen 1000
    link/loopback 00:00:00:00:00:00 brd 00:00:00:00:00:00
    RX:  bytes packets errors dropped  missed   mcast           
          2592      32      0       0       0       0 
    RX errors:  length    crc   frame    fifo overrun
                     0      0       0       0       0 
    TX:  bytes packets errors dropped carrier collsns           
          2592      32      0       0       0       0 
    TX errors: aborted   fifo  window heartbt transns
                     0      0       0       0       0 

```

## Neighbor Discovery (ARP)

Monitor the ARP cache to verify Layer 2 connectivity between IP addresses and MAC addresses use:

```
ip neigh show
192.168.100.1 dev wlan0 lladdr d4:00:68:a2:02:a8 STALE 
192.168.100.6 dev wlan0 lladdr 28:e6:a9:67:59:6e REACHABLE 
fe80::1 dev wlan0 lladdr d4:00:68:a2:02:a8 router REACHABLE
```
## Physical Link Diagnostics

ethtool to query the NIC driver for hardware level status
```
sudo ethtool lo
Settings for lo:
	Link detected: yes

```

## Packet-Level Monitoring

For deep inspection of Layer 2 Frames, use tcpdump or wireshark. 
To passively monitor all wireless traffic, switch the interface to **monitor mode**
using **iw** and capture **tcpdump -i wlan0**

sudo tcpdump -i wlan0
sudo tcpdump -i wlan0 -e -n -q -v
-e option show Ethernet frame header (MAC addresses)
-n skipds DNS resolution
-q redices protocol vorbosity
-v full protocol decode

```
sudo tcpdump -i eth0 -e -n -q -v

tcpdump: listening on wlan0, link-type EN10MB (Ethernet), snapshot length 262144 bytes
01:03:40.573044 d4:00:68:a2:02:a8 > 6c:f3:ee:ba:64:17, IPv6, length 86: (hlim 255, next-header ICMPv6 (58) payload length: 32) fe80::1 > 2806:2f0:5160:fa94::3: [icmp6 sum ok] ICMP6, neighbor solicitation, length 32, who has 2806:2f0:5160:fa94::3
	  source link-address option (1), length 8 (1): d4:00:68:a2:02:a8
01:03:40.573172 6c:f3:ee:ba:64:17 > d4:00:68:a2:02:a8, IPv6, length 78: (hlim 255, next-header ICMPv6 (58) payload length: 24) 2806:2f0:5160:fa94::3 > fe80::1: [icmp6 sum ok] ICMP6, neighbor advertisement, length 24, tgt is 2806:2f0:5160:fa94::3, Flags [solicited]
01:03:40.653995 d4:00:68:a2:02:a8 > 6c:f3:ee:ba:64:17, IPv4, length 91: (tos 0x0, ttl 49, id 11425, offset 0, flags [DF], proto TCP (6), length 77)
    140.82.114.26.443 > 192.168.100.16.39610: tcp 25
01:03:40.654537 6c:f3:ee:ba:64:17 > d4:00:68:a2:02:a8, IPv4, length 95: (tos 0x0, ttl 64, id 20529, offset 0, flags [DF], proto TCP (6), length 81)
    192.168.100.16.39610 > 140.82.114.26.443: tcp 29
01:03:40.716061 d4:00:68:a2:02:a8 > 6c:f3:ee:ba:64:17, IPv4, length 66: (tos 0x0, ttl 49, id 11426, offset 0, flags [DF], proto TCP (6), length 52)
    140.82.114.26.443 > 192.168.100.16.39610: tcp 0
01:03:41.934304 c4:e5:32:35:12:f2 > ff:ff:ff:ff:ff:ff, IPv4, length 100: (tos 0x0, ttl 64, id 24681, offset 0, flags [DF], proto UDP (17), length 86)
    192.168.100.4.53702 > 255.255.255.255.9999: UDP, length 58
01:03:45.313423 d4:00:68:a2:02:a8 > 33:33:00:00:00:01, IPv6, length 174: (hlim 255, next-header ICMPv6 (58) payload length: 120) fe80::1 > ff02::1: [icmp6 sum ok] ICMP6, router advertisement, length 120
	hop limit 64, Flags [managed, other stateful], pref medium, router lifetime 1800s, reachable time 0ms, retrans timer 0ms
	  prefix info option (3), length 32 (4): 2806:2f0:5160:fa94::/64, Flags [onlink, auto], valid time 259200s, pref. time 86000s
	  route info option (24), length 24 (3):  2806:2f0:5160:fa94::/64, pref=high, lifetime=259200s
	  rdnss option (25), length 40 (5):  lifetime 1200s, addr: 2806:2f0:350:2300::2 addr: 2001:4860:4860::8888
	  source link-address option (1), length 8 (1): d4:00:68:a2:02:a8
01:03:45.328906 6c:f3:ee:ba:64:17 > 33:33:00:00:00:16, IPv6, length 130: (hlim 1, next-header Options (0) payload length: 76) fe80::cf63:1c95:c75d:bcd6 > ff02::16: HBH (rtalert: 0x0000) (padn) [icmp6 sum ok] ICMP6, multicast listener report v2, 3 group record(s) [gaddr ff02::1:ff00:3 to_ex, 0 source(s)] [gaddr ff02::1:ff60:2281 to_ex, 0 source(s)] [gaddr ff02::1:ff5d:bcd6 to_ex, 0 source(s)]
01:03:45.620948 c4:e5:32:35:12:f2 > 01:00:5e:00:00:fb, IPv4, length 410: (tos 0x0, ttl 255, id 42673, offset 0, flags [DF], proto UDP (17), length 396)
    192.168.100.4.5353 > 224.0.0.251.5353: UDP, length 368
01:03:45.621677 c4:e5:32:35:12:f2 > 33:33:00:00:00:fb, IPv6, length 430: (flowlabel 0x242b2, hlim 255, next-header UDP (17) payload length: 376) fe80::c6e5:32ff:fe35:12f2.5353 > ff02::fb.5353: [udp sum ok] UDP, length 368
01:03:45.622059 c4:e5:32:35:12:f2 > 01:00:5e:00:00:fb, IPv4, length 122: (tos 0x0, ttl 255, id 42679, offset 0, flags [DF], proto UDP (17), length 108)
    192.168.100.4.5353 > 224.0.0.251.5353: UDP, length 80
01:03:45.622427 c4:e5:32:35:12:f2 > 01:00:5e:00:00:fb, IPv4, length 104: (tos 0x0, ttl 255, id 42680, offset 0, flags [DF], proto UDP (17), length 90)
    192.168.100.4.5353 > 224.0.0.251.5353: UDP, length 62
01:03:45.622815 c4:e5:32:35:12:f2 > 33:33:00:00:00:fb, IPv6, length 124: (flowlabel 0x242b2, hlim 255, next-header UDP (17) payload length: 70) fe80::c6e5:32ff:fe35:12f2.5353 > ff02::fb.5353: [udp sum ok] UDP, length 62
01:03:45.825819 c4:e5:32:35:12:f2 > 01:00:5e:00:00:fb, IPv4, length 122: (tos 0x0, ttl 255, id 42705, offset 0, flags [DF], proto UDP (17), length 108)
    192.168.100.4.5353 > 224.0.0.251.5353: UDP, length 80
01:03:45.928057 c4:e5:32:35:12:f2 > 01:00:5e:00:00:fb, IPv4, length 262: (tos 0x0, ttl 255, id 42727, offset 0, flags [DF], proto UDP (17), length 248)
    192.168.100.4.5353 > 224.0.0.251.5353: UDP, length 220
01:03:45.928716 c4:e5:32:35:12:f2 > 33:33:00:00:00:fb, IPv6, length 282: (flowlabel 0x242b2, hlim 255, next-header UDP (17) payload length: 228) fe80::c6e5:32ff:fe35:12f2.5353 > ff02::fb.5353: [udp sum ok] UDP, length 220
01:03:46.030445 c4:e5:32:35:12:f2 > 01:00:5e:00:00:fb, IPv4, length 122: (tos 0x0, ttl 255, id 42740, offset 0, flags [DF], proto UDP (17), length 108)
    192.168.100.4.5353 > 224.0.0.251.5353: UDP, length 80
01:03:46.048843 6c:f3:ee:ba:64:17 > 33:33:00:00:00:16, IPv6, length 130: (hlim 1, next-header Options (0) payload length: 76) fe80::cf63:1c95:c75d:bcd6 > ff02::16: HBH (rtalert: 0x0000) (padn) [icmp6 sum ok] ICMP6, multicast listener report v2, 3 group record(s) [gaddr ff02::1:ff00:3 to_ex, 0 source(s)] [gaddr ff02::1:ff60:2281 to_ex, 0 source(s)] [gaddr ff02::1:ff5d:bcd6 to_ex, 0 source(s)]
01:03:46.235786 c4:e5:32:35:12:f2 > 01:00:5e:00:00:fb, IPv4, length 262: (tos 0x0, ttl 255, id 42780, offset 0, flags [DF], proto UDP (17), length 248)
    192.168.100.4.5353 > 224.0.0.251.5353: UDP, length 220
01:03:46.236163 c4:e5:32:35:12:f2 > 33:33:00:00:00:fb, IPv6, length 282: (flowlabel 0x242b2, hlim 255, next-header UDP (17) payload length: 228) fe80::c6e5:32ff:fe35:12f2.5353 > ff02::fb.5353: [udp sum ok] UDP, length 220
01:03:46.236372 c4:e5:32:35:12:f2 > 01:00:5e:00:00:fb, IPv4, length 116: (tos 0x0, ttl 255, id 42781, offset 0, flags [DF], proto UDP (17), length 102)
    192.168.100.4.5353 > 224.0.0.251.5353: UDP, length 74
01:03:46.440038 c4:e5:32:35:12:f2 > 01:00:5e:00:00:fb, IPv4, length 262: (tos 0x0, ttl 255, id 42816, offset 0, flags [DF], proto UDP (17), length 248)
    192.168.100.4.5353 > 224.0.0.251.5353: UDP, length 220
01:03:46.440575 c4:e5:32:35:12:f2 > 33:33:00:00:00:fb, IPv6, length 282: (flowlabel 0x242b2, hlim 255, next-header UDP (17) payload length: 228) fe80::c6e5:32ff:fe35:12f2.5353 > ff02::fb.5353: [udp sum ok] UDP, length 220
01:03:46.545473 c4:e5:32:35:12:f2 > 01:00:5e:00:00:fb, IPv4, length 356: (tos 0x0, ttl 255, id 42817, offset 0, flags [DF], proto UDP (17), length 342)
    192.168.100.4.5353 > 224.0.0.251.5353: UDP, length 314
01:03:46.549083 c4:e5:32:35:12:f2 > 33:33:00:00:00:fb, IPv6, length 376: (flowlabel 0x242b2, hlim 255, next-header UDP (17) payload length: 322) fe80::c6e5:32ff:fe35:12f2.5353 > ff02::fb.5353: [udp sum ok] UDP, length 314
01:03:46.549425 c4:e5:32:35:12:f2 > 01:00:5e:00:00:fb, IPv4, length 104: (tos 0x0, ttl 255, id 42818, offset 0, flags [DF], proto UDP (17), length 90)
    192.168.100.4.5353 > 224.0.0.251.5353: UDP, length 62
01:03:46.550480 c4:e5:32:35:12:f2 > 33:33:00:00:00:fb, IPv6, length 124: (flowlabel 0x242b2, hlim 255, next-header UDP (17) payload length: 70) fe80::c6e5:32ff:fe35:12f2.5353 > ff02::fb.5353: [udp sum ok] UDP, length 62
01:03:46.747981 c4:e5:32:35:12:f2 > 01:00:5e:00:00:fb, IPv4, length 791: (tos 0x0, ttl 255, id 42844, offset 0, flags [DF], proto UDP (17), length 777)
    192.168.100.4.5353 > 224.0.0.251.5353: UDP, length 749
01:03:46.749215 c4:e5:32:35:12:f2 > 33:33:00:00:00:fb, IPv6, length 811: (flowlabel 0x242b2, hlim 255, next-header UDP (17) payload length: 757) fe80::c6e5:32ff:fe35:12f2.5353 > ff02::fb.5353: [udp sum ok] UDP, length 749
01:03:46.937568 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 74: (tos 0x0, ttl 64, id 16963, offset 0, flags [DF], proto TCP (6), length 60)
    192.168.100.15.57844 > 192.168.100.16.8989: tcp 0
01:03:46.937697 6c:f3:ee:ba:64:17 > 74:70:fd:b0:e1:bd, IPv4, length 74: (tos 0x0, ttl 64, id 0, offset 0, flags [DF], proto TCP (6), length 60)
    192.168.100.16.8989 > 192.168.100.15.57844: tcp 0
01:03:46.940130 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 66: (tos 0x0, ttl 64, id 16964, offset 0, flags [DF], proto TCP (6), length 52)
    192.168.100.15.57844 > 192.168.100.16.8989: tcp 0
01:03:46.940405 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 75: (tos 0x0, ttl 64, id 16965, offset 0, flags [DF], proto TCP (6), length 61)
    192.168.100.15.57844 > 192.168.100.16.8989: tcp 9
01:03:46.940450 6c:f3:ee:ba:64:17 > 74:70:fd:b0:e1:bd, IPv4, length 66: (tos 0x0, ttl 64, id 55998, offset 0, flags [DF], proto TCP (6), length 52)
    192.168.100.16.8989 > 192.168.100.15.57844: tcp 0
01:03:46.941656 6c:f3:ee:ba:64:17 > 74:70:fd:b0:e1:bd, IPv4, length 1514: (tos 0x0, ttl 64, id 55999, offset 0, flags [DF], proto TCP (6), length 1500)
    192.168.100.16.8989 > 192.168.100.15.57844: tcp 1448
01:03:46.941667 6c:f3:ee:ba:64:17 > 74:70:fd:b0:e1:bd, IPv4, length 1514: (tos 0x0, ttl 64, id 56000, offset 0, flags [DF], proto TCP (6), length 1500)
    192.168.100.16.8989 > 192.168.100.15.57844: tcp 1448
01:03:46.941672 6c:f3:ee:ba:64:17 > 74:70:fd:b0:e1:bd, IPv4, length 1266: (tos 0x0, ttl 64, id 56001, offset 0, flags [DF], proto TCP (6), length 1252)
    192.168.100.16.8989 > 192.168.100.15.57844: tcp 1200
01:03:46.941709 6c:f3:ee:ba:64:17 > 74:70:fd:b0:e1:bd, IPv4, length 1514: (tos 0x0, ttl 64, id 56002, offset 0, flags [DF], proto TCP (6), length 1500)
    192.168.100.16.8989 > 192.168.100.15.57844: tcp 1448
01:03:46.941714 6c:f3:ee:ba:64:17 > 74:70:fd:b0:e1:bd, IPv4, length 1514: (tos 0x0, ttl 64, id 56003, offset 0, flags [DF], proto TCP (6), length 1500)
    192.168.100.16.8989 > 192.168.100.15.57844: tcp 1448
01:03:46.941739 6c:f3:ee:ba:64:17 > 74:70:fd:b0:e1:bd, IPv4, length 242: (tos 0x0, ttl 64, id 56004, offset 0, flags [DF], proto TCP (6), length 228)
    192.168.100.16.8989 > 192.168.100.15.57844: tcp 176
01:03:46.943886 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 66: (tos 0x0, ttl 64, id 16966, offset 0, flags [DF], proto TCP (6), length 52)
    192.168.100.15.57844 > 192.168.100.16.8989: tcp 0
01:03:46.945971 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 66: (tos 0x0, ttl 64, id 16967, offset 0, flags [DF], proto TCP (6), length 52)
    192.168.100.15.57844 > 192.168.100.16.8989: tcp 0
01:03:46.946003 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 66: (tos 0x0, ttl 64, id 16968, offset 0, flags [DF], proto TCP (6), length 52)
    192.168.100.15.57844 > 192.168.100.16.8989: tcp 0
01:03:46.946650 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 66: (tos 0x0, ttl 64, id 16969, offset 0, flags [DF], proto TCP (6), length 52)
    192.168.100.15.57844 > 192.168.100.16.8989: tcp 0
01:03:46.946692 6c:f3:ee:ba:64:17 > 74:70:fd:b0:e1:bd, IPv4, length 66: (tos 0x0, ttl 64, id 56005, offset 0, flags [DF], proto TCP (6), length 52)
    192.168.100.16.8989 > 192.168.100.15.57844: tcp 0
01:03:47.259297 c4:e5:32:35:12:f2 > 01:00:5e:00:00:fb, IPv4, length 116: (tos 0x0, ttl 255, id 42939, offset 0, flags [DF], proto UDP (17), length 102)
    192.168.100.4.5353 > 224.0.0.251.5353: UDP, length 74
01:03:47.669961 c4:e5:32:35:12:f2 > 01:00:5e:00:00:fb, IPv4, length 791: (tos 0x0, ttl 255, id 42975, offset 0, flags [DF], proto UDP (17), length 777)
    192.168.100.4.5353 > 224.0.0.251.5353: UDP, length 749
01:03:47.670688 c4:e5:32:35:12:f2 > 33:33:00:00:00:fb, IPv6, length 811: (flowlabel 0x242b2, hlim 255, next-header UDP (17) payload length: 757) fe80::c6e5:32ff:fe35:12f2.5353 > ff02::fb.5353: [udp sum ok] UDP, length 749
^C
48 packets captured
48 packets received by filter
0 packets dropped by kernel



Filtering by MAC
$ sudo tcpdump -i wlan0 -e -n -q -e -v 'ether src host 74:70:fd:b0:e1:bd'

00:57:48.061017 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 75: (tos 0x0, ttl 64, id 37681, offset 0, flags [DF], proto TCP (6), length 61)
    192.168.100.15.33794 > 192.168.100.16.8989: tcp 9
00:57:48.061024 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 75: (tos 0x0, ttl 64, id 54052, offset 0, flags [DF], proto TCP (6), length 61)
    192.168.100.15.33060 > 192.168.100.16.8989: tcp 9
00:57:48.061034 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 75: (tos 0x0, ttl 64, id 50267, offset 0, flags [DF], proto TCP (6), length 61)
    192.168.100.15.34088 > 192.168.100.16.8989: tcp 9
00:57:48.061198 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 75: (tos 0x0, ttl 64, id 9461, offset 0, flags [DF], proto TCP (6), length 61)
    192.168.100.15.33010 > 192.168.100.16.8989: tcp 9
00:57:48.061220 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 75: (tos 0x0, ttl 64, id 23068, offset 0, flags [DF], proto TCP (6), length 61)
    192.168.100.15.33424 > 192.168.100.16.8989: tcp 9
00:57:48.061229 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 75: (tos 0x0, ttl 64, id 3412, offset 0, flags [DF], proto TCP (6), length 61)
    192.168.100.15.34194 > 192.168.100.16.8989: tcp 9
00:57:48.061236 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 75: (tos 0x0, ttl 64, id 50770, offset 0, flags [DF], proto TCP (6), length 61)
    192.168.100.15.34518 > 192.168.100.16.8989: tcp 9
00:57:48.061246 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 75: (tos 0x0, ttl 64, id 18867, offset 0, flags [DF], proto TCP (6), length 61)
    192.168.100.15.34130 > 192.168.100.16.8989: tcp 9
00:57:48.069375 74:70:fd:b0:e1:bd > 6c:f3:ee:ba:64:17, IPv4, length 75: (tos 0x0, ttl 64, id 5505, offset 0, flags [DF], proto TCP (6), length 61)

```

## Using iftop

```
iftop
                12.5Kb          25.0Kb          37.5Kb          50.0Kb    62.5Kb
└───────────────┴───────────────┴───────────────┴───────────────┴───────────────
st-routers.mcast.net       => 192.168.100.6                 0b      0b      0b
                           <=                             912b    912b    866b
orangepi4pro               => 192.168.100.6                 0b    354b    354b
                           <=                               0b    274b    274b
192.168.100.255            => 192.168.100.6                 0b      0b      0b
                           <=                               0b    101b     88b
239.255.255.250            => 192.168.100.6                 0b      0b      0b
                           <=                             252b    101b     88b
orangepi4pro               => lb-140-82-113-25-iad.gith     0b     42b     10b
                           <=                               0b     42b     10b
orangepi4pro               => 2600:9000:233e:9200:12:bd     0b      0b   1.20Kb
                           <=                               0b      0b   3.29Kb
orangepi4pro               => _gateway                      0b      0b    186b
                           <=                               0b      0b    279b
mdns.mcast.net             => 192.168.100.6                 0b      0b      0b
                           <=                               0b      0b     58b
255.255.255.255            => 192.168.100.2                 0b      0b      0b
                           <=                               0b      0b     57b
────────────────────────────────────────────────────────────────────────────────
TX:             cum:   20.9KB   peak:   25.0Kb  rates:      0b    395b   1.77Kb
RX:                    48.3KB           68.8Kb           1.14Kb  1.40Kb  4.98Kb
TOTAL:                 69.2KB           93.8Kb           1.14Kb  1.78Kb  6.75Kb
```

## To Debug Makefile

make -d
make --debug=b       basic information
make -p              print rules and variables
hexdump -C Makefile
