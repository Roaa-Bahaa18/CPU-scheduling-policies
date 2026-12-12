all : lab6

lab6 : cpu_scheduling.cpp
	g++ -o lab6 cpu_scheduling.cpp

clean :
	rm -f lab6