all : exec

exec : main.o year_data.o crash_data.o age_data.o 
	gcc main.o year_data.o crash_data.o age_data.o -o exec
	
main.o : main.c year_data.h age_data.h crash_data.h 
	gcc -c main.c -o main.o
	
year_data.o: year_data.c year_data.h
	gcc -c year_data.c -o year_data.o
	
crash_data.o: crash_data.c crash_data.h 
	gcc -c crash_data.c -o crash_data.o 
	
age_data.o: age_data.c age_data.h 
	gcc -c age_data.c -o age_data.o 
	
clean:
	rm -f *o
	rm -f exec 

