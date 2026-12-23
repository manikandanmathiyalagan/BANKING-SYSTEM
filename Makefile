out: main.o accounts.o customer.o list.o transaction.o save.o input.o
	cc -o a.out main.o accounts.o customer.o list.o transaction.o save.o input.o -lm

main.o: main.c banking.h
	cc -c main.c

accounts.o: accounts.c banking.h
	cc -c accounts.c

customer.o: customer.c banking.h
	cc -c customer.c

list.o: list.c banking.h
	cc -c list.c

transaction.o: transaction.c banking.h
	cc -c transaction.c

save.o: save.c banking.h
	cc -c save.c

input.o: input.c banking.h
	cc -c input.c

clean:
	rm -f *.o a.out
