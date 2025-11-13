# Q1. who:-It displays the information about all the users who have logged into the system currently
# who
# adminpc  :0           2025-07-24 10:57 (:0)

# Q2. whoami:-It shows the current logged in user's username
# whoami
# adminpc

# Q3. pwd:-It shows the present working directory
# pwd
# /home/adminpc

# Q4. date:-It displays the current date and time
# date
# Thursday 24 July 2025 11:27:34 AM IST

# Q5. ls:-It lists the files and directories in current directory
# ls
# a.out  ass3.c  Desktop    Downloads  Pictures  sampleFile.txt  Templates  xyz
# arif   a.txt   Documents  Music      Public    snap            Videos

# Q6. mkdir test:-It creates a directory named 'test'
# mkdir test
# ls
# a.out   a.txt      Downloads  Public          Templates  xyz
# arif    Desktop    Music      sampleFile.txt  test
# ass3.c  Documents  Pictures   snap            Videos

# Q7. clear:-It clears the terminal screen
# clear

# Q8. cd test:-It changes the current directory to 'test'
# cd test

# Q9. df:-It shows the disk space usage of file systems
# df
# Filesystem     1K-blocks     Used Available Use% Mounted on
# udev             7977236        0   7977236   0% /dev
# tmpfs            1605380     2264   1603116   1% /run
# /dev/nvme0n1p6 205902724 67997752 127372876  35% /
# tmpfs            8026896        0   8026896   0% /dev/shm
# tmpfs               5120        4      5116   1% /run/lock
# tmpfs            8026896        0   8026896   0% /sys/fs/cgroup
# ...

# Q10. rmdir test:-It removes the directory named 'test'
# cd ..
# rmdir test
# ls
# a.out  ass3.c  Desktop    Downloads  Pictures  sampleFile.txt  Templates  xyz
# arif   a.txt   Documents  Music      Public    snap            Videos

# Q11. cat sample.txt:-It displays the contents of 'sample.txt'
# vi sample.txt
# cat sample.txt
# Hello!
# Have a good day!

# Q12. cp sample.txt copy_of_sample.txt:-It copies 'sample.txt' to 'copy_of_sample.txt'
# cp sample.txt copy_of_sample.txt
# cat copy_of_sample.txt
# Hello!
# Have a good day!

# Q13. mv copy_of_sample.txt sample2.txt:-It renames 'copy_of_sample.txt' to 'sample2.txt'
# mv copy_of_sample.txt sample2.txt
# cat sample2.txt
# Hello!
# Have a good day!

# Q14. rm sample2.txt:-It deletes the file named 'sample2.txt'
# rm sample2.txt

# Q15. stat sample.txt:-It shows detailed information about the file 'sample.txt'
# stat sample.txt
# File: sample.txt
# Size: 24        	Blocks: 8          IO Block: 4096   regular file
# Device: 10306h/66310d	Inode: 2624098     Links: 1
# Access: (0664/-rw-rw-r--)  Uid: ( 1000/ adminpc)   Gid: ( 1000/ adminpc)
# Access: 2025-07-24 11:31:23.617921943 +0530
# Modify: 2025-07-24 11:31:15.953853719 +0530
# Change: 2025-07-24 11:31:15.953853719 +0530
# Birth: -

# Q16. ln test1.txt test2.txt:-It creates a hard link from test1.txt to test2.txt
# vi test1.txt
# ln test1.txt test2.txt

# Q17. tty:-It displays the terminal file associated with the current session
# tty
# /dev/pts/0

# Q18. uname:-It displays the name of the operating system
# uname
# Linux

# Q19. umask:-It displays the current user's default file permission mask
# umask
# 0002

# Q20. find . -name "sample.txt":-It searches for 'sample.txt' in current and subdirectories
# find . -name "sample.txt"
# ./sample.txt

# Q21. sort numbers.txt:-It sorts the contents of the file 'numbers.txt'
# vi numbers.txt
# sort numbers.txt
# 1
# 2
# 3
# 4
# 6
# 9

# Q22. ps:-It displays currently running processes associated with the terminal
# ps
#     PID TTY          TIME CMD
#    4602 pts/0    00:00:00 bash
#    8227 pts/0    00:00:00 ps

# Q23. chmod 777 test1.txt:-It gives read, write, execute permission to all users for test1.txt
# chmod 777 test1.txt

# Q24. grep "good" sample.txt:-It searches for the word "good" in sample.txt
# grep "good" sample.txt
# Have a good day!

# Q25. touch sample.txt:-It updates the access and modification time of sample.txt to current time
# touch sample.txt
# ls -l sample.txt
# -rw-rw-r-- 1 adminpc adminpc 24 Jul 24 11:41 sample.txt

# Q26. more sample.txt:-It shows the contents of sample.txt page by page
# more sample.txt
# Hello!
# Have a good day!

# Q27. head & tail info.txt:-It displays the first and last 10 lines of info.txt
# vi info.txt
# head info.txt
# This is a sample line of text.
# Each line represents a separate entry.
# You can view this using the more command.
# Or use less for more control.
# Text files are useful for logs and data.
# Shell commands can manipulate text easily.
# Try grep to search patterns.
# Sort to order lines alphabetically or numerically.
# Use awk or sed for advanced processing.
# cat displays the full file.

# tail info.txt
# head shows the top few lines.
# tail shows the last few lines.
# combine tail -f to monitor changes.
# echo can append lines to a file.
# touch creates an empty file.
# rm deletes a file.
# cp copies a file.
# mv moves or renames a file.
# chmod changes permissions.
# Now you have 20 lines!


# Q28. top:-It dynamically displays real-time system statistics
# top
# top - 11:48:42 up 51 min,  1 user,  load average: 0.31, 0.42, 0.40
# Tasks: 301 total,   1 running, 300 sleeping,   0 stopped,   0 zombie
# %Cpu(s):  6.9 us,  0.7 sy,  0.0 ni, 92.3 id,  0.1 wa,  0.0 hi,  0.0 si,  0.0 st
# MiB Mem :  15677.5 total,  11382.4 free,   2054.5 used,   2240.7 buff/cache
# MiB Swap:   2048.0 total,   2048.0 free,      0.0 used.  12922.1 avail Mem 
# 
#     PID USER      PR  NI    VIRT    RES    SHR S  %CPU  %MEM     TIME+ COMMAND  
#    4667 adminpc   20   0 2869072 482512 126652 S  52.2   3.0   1:25.67 Isolate+ 
#    3568 adminpc   20   0 4333328 511432 240240 S  19.9   3.2   3:13.37 firefox  
#    1643 adminpc   20   0 4662900 261612 104580 S   9.0   1.6   1:07.38 gnome-s+ 
#    1513 adminpc   20   0  528132  80128  47400 S   4.3   0.5   0:41.69 Xorg     
#    1497 adminpc    9 -11 3318380  20372  15556 S   3.0   0.1   2:59.91 pulseau+ 
#    4778 adminpc   20   0  901128  62180  41088 S   2.3   0.4   0:08.82 gedit    
#     175 root      20   0       0      0      0 I   0.7   0.0   0:04.21 kworker+ 

# Q29. kill:-It terminates a process
# kill
# kill: usage: kill [-s sigspec | -n signum | -sigspec] pid | jobspec ... or kill -l [sigspec]

# Q30. history:-It displays the list of previously executed commands
# history
#   305  who
#   306  whoami
#   307  pwd
#   308  date
#   309  Is
#   310  ls
#   311  mkdir
#   312  mkdir test
#   313  ls
#   314  clear
#   315  cd test
#   316  df
#   317  rmdir test
#   318  rmdir -r test
#   319  rmdir -f test
#   320  cd ..
#   321  rmdir test
#   322  ls
#   323  cat
#   324  vi sample.txt
#   325  cat sample.txt
#   326  cp sample.txt copy_of_sample.txt
#   327  cat copy_of_sample.txt 
#   328  mv copy_of_sample.txt sample2.txt
#   329  cat sample2.txt
#   330  rm sample2.txt
#   331  stat sample.txt
#   332  ln
#   333  vi test1.txt
#   334  vi test2.txt
#   335  ln test1.txt test2.txt 
#   336  rm test2.txt 
#   337  ln test1.txt test2.txt 
#   338  tty 
#   339  uname
#   340  umask
#   341  find
#   342  find . -name "file.txt"
#   343  find . -name "sample.txt"
#   344  sort
#   345  sort names.txt
#   346  sort numbers.txt
#   347  vi numbers.txt
#   348  sort numbers.txt
#   349  ps 
#   350  chmod 777 file1
#   351  chmod 777 test1.txt 
#   352  grep
#   353  grep "good" sample.txt 
#   354  touch sample.txt 
#   355  ls -l sample.txt
#   356  more 
#   357  more sample.txt
#   358  less sample.txt
#   359  vi info.txt
#   360  head info.txt 
#   361  tail info.txt 
#   362  vi info.txt
#   363  rm info.txt 
#   364  vi info.txt
#   365  rm info.txt 
#   366  vi info.txt
#   367  top
#   368  history

# Q31. du info.txt:-It shows disk usage of the file info.txt
# du info.txt
# 4	info.txt

# Q32. ping 8.8.8.8:-It checks network connectivity to Google’s DNS server
# ping 8.8.8.8
# PING 8.8.8.8 (8.8.8.8) 56(84) bytes of data.
# 64 bytes from 8.8.8.8: icmp_seq=1 ttl=118 time=27.4 ms
# 64 bytes from 8.8.8.8: icmp_seq=2 ttl=118 time=27.9 ms
# 64 bytes from 8.8.8.8: icmp_seq=3 ttl=118 time=26.8 ms
# 64 bytes from 8.8.8.8: icmp_seq=4 ttl=118 time=27.9 ms
# ^C
# --- 8.8.8.8 ping statistics ---
# 4 packets transmitted, 4 received, 0% packet loss, time 3005ms
# rtt min/avg/max/mdev = 26.840/27.509/27.905/0.428 ms

# Q33. wc info.txt:-It counts lines, words, and characters in the file info.txt
# wc info.txt
# 21 113 630 info.txt

# Q34. Redirect output of ls to sample.txt (overwrite)
# ls > sample.txt
# (No output, contents of directory saved to sample.txt)

# Append output of ls to sample.txt
# ls >> sample.txt
# (No output, appended contents to sample.txt)

# Q35. ls | wc -l:-It counts the number of entries in current directory using a pipe
# ls | wc -l
# 20
