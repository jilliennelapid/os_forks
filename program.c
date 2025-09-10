// COP4610 - Operating Systems Concepts
// Jillienne Lapid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

// Function to check in the passed in value is a prime number
int checkPrime(int n)
{
	// Base Cases of 0 and 1
	if(n <= 1)
	{
		return 0;
	}
	
	// If the value is divisible by 2, then it is not prime
	int p;
	for(p = 2; p < n; p++)
	{
		if(n % p == 0)
		{
			return 0;
		}
	}

	// If it passes the check, then it is prime
	// Return True (1)
	return 1;
}


// Main Function
int main(int argc, char *argv[])
{
	// Creating three simple pipes, one for each child
	int fd1[2];
	int fd2[2];
	int fd3[2];

	pipe(fd1);
	pipe(fd2);
	pipe(fd3);
	

	// Two arguments passed in, One Child to be made
	if(argc == 3)
	{	
		// Get the passed in range values
		int r1 = atoi(argv[1]);
		int r2 = atoi(argv[2]);
		
		// Used for final count of prime numbers at the end
		int finalCount = 0;

		printf("I am the Parent with PID: %d. I am sending range %d-%d to Child 1.\n", getpid(), r1, r2);
			
		// Create the fork to make the single child
		int rc = fork();

		// If Fork Fails
		if (rc < 0)
		{
			fprintf(stderr, "Fork Failed!\n");
			exit(1);
		}
		// If Fork Succeeds, Child Logic
		else if (rc == 0)
		{
			// Prepare to write
			close(fd1[0]);

			// Get the range values
			int r1 = atoi(argv[1]);
			int r2 = atoi(argv[2]);

			printf("I am Child 1 with PID: %d. I was given the search range of %d-%d.\n", getpid(), r1, r2);

			// Iterate through the range of values, and check for if each one is prime or not
			int a;
			for (a = r1; a <= r2; a++)
			{
				int validate = checkPrime(a);
				
				// If the number is prime, write the value to the pipe
				if (validate == 1)
				{
					write(fd1[1], &a, sizeof(int));
				}
			}

			// Close the writing end when finished
			close(fd1[1]);
	
		}
		// If Fork Succeeds, Parent Logic
		else
		{
			// Prepare for reading
			// Print out Child 1 Numbers
			close(fd1[1]);
			printf("This is the Parent again, and I received the following prime numbers from Child 1: ");
			
			// Continously read all data from the pipe
			// Print out each value from the pipe and count how many numbers are read.
			int value = 0;
			while (read(fd1[0], &value, sizeof(int)) > 0)
			{
				printf("%d ", value);
				finalCount++;
			}

			printf("\n");
			// Close the reading end when finished
			close(fd1[0]);
			
			// Print the total number of prime numbers
			printf("Total number of Prime Numbers: %d.\n", finalCount);
		}
	}
	// 4 arguments passed in, Two Children to be made
	else if (argc == 5)
	{
		// Read the passed in range value arguments
		int r1 = atoi(argv[1]);
		int r2 = atoi(argv[2]);
		int r3 = atoi(argv[3]);
		int r4 = atoi(argv[4]);
		
		int finalCount = 0;

        printf("I am the Parent with PID: %d. I am sending range %d-%d to Child 1, and range %d-%d to Child 2.\n", getpid(), r1, r2, r3, r4);
		
		// Fork for the first child
		int rc1 = fork();

		if (rc1 < 0)
		{
			fprintf(stderr, "Fork Failed!\n");
			exit(1);
		}
		else if (rc1 == 0)
		{
			close(fd1[0]);
			int r1 = atoi(argv[1]);
			int r2 = atoi(argv[2]);

			printf("I am Child 1 with PID: %d. I was given the search range of %d-%d.\n", getpid(), r1, r2);

			int a;

			for (a = r1; a <= r2; a++)
			{
					int validate = checkPrime(a);

					if (validate == 1)
					{
							write(fd1[1], &a, sizeof(int));
					}
			}

			close(fd1[1]);
			exit(0);
		}

		// Fork for the second child
		int rc2 = fork();
		
		if(rc2 < 0)
		{
			fprintf(stderr, "Fork Failed!\n");
			exit(1);

		}
		else if (rc2 == 0)
		{
			close(fd2[0]);
			int r3 = atoi(argv[3]);
			int r4 = atoi(argv[4]);

			printf("I am Child 2 with PID %d. I was given the search range of %d-%d.\n", getpid(), r3, r4);

			int b;
			
			for(b = r3; b <= r4; b++)
			{
				int validate = checkPrime(b);
				
				if (validate == 1)
				{
					write(fd2[1], &b, sizeof(int));
				}
			}
			
			close(fd2[1]);

		}
		// Parent Logic
		else
		{
			// Iterate through each pipe for each child, printing out the values read from each pipe
			// and getting a grand total of how many prime numbers there are.

			// Print out Child 1 Numbers
			close(fd1[1]);
			printf("This is the Parent again, and I received the following prime numbers from Child 1: ");

			int value1 = 0;
			while (read(fd1[0], &value1, sizeof(int)) > 0)
			{
					printf("%d ", value1);
					finalCount++;		
			}

			printf("\n");
			close(fd1[0]);
			
			// Print out Child 2 Numbers
			close(fd2[1]);
			printf("This is the Parent again, and I received the following prime numbers from Child 2: ");

			int value2 = 0;
			while (read(fd2[0], &value2, sizeof(int)) > 0)
			{
				printf("%d ", value2);
				finalCount++;
			}

			printf("\n");
		
			// Print out total prime numbers found
			printf("Total number of Prime Numbers: %d.\n", finalCount);
		}
	
	}
	// 6 arguments passed in, Three Children to be made
	else if (argc == 7)
	{	
		// Read the range value arguments
		int r1 = atoi(argv[1]);
		int r2 = atoi(argv[2]);
		int r3 = atoi(argv[3]);
		int r4 = atoi(argv[4]);
		int r5 = atoi(argv[5]);
		int r6 = atoi(argv[6]);

		int finalCount = 0;

		printf("I am the Parent with PID: %d. I am sending range %d-%d to Child 1, range %d-%d to Child 2, and range %d-%d to Child 3.\n", getpid(), r1, r2, r3, r4, r5, r6);

		// Fork for the first child
		int rc1 = fork();

		if (rc1 < 0)
		{
				fprintf(stderr, "Fork Failed!\n");
				exit(1);
		}
		else if (rc1 == 0)
		{
			close(fd1[0]);
			int r1 = atoi(argv[1]);
			int r2 = atoi(argv[2]);

			printf("I am Child 1 with PID: %d. I was given the search range of %d-%d.\n", getpid(), r1, r2);

			int a;

			for (a = r1; a <= r2; a++)
			{
				int validate = checkPrime(a);

				if (validate == 1)
				{
						write(fd1[1], &a, sizeof(int));
				}
			}

			close(fd1[1]);
			exit(0);
		}

		// Fork for the second child
		int rc2 = fork();
		
		if(rc2 < 0)
		{
			fprintf(stderr, "Fork Failed!\n");
			exit(1);
		}
		else if (rc2 == 0)
		{
			close(fd2[0]);
			int r3 = atoi(argv[3]);
			int r4 = atoi(argv[4]);
		
			printf("I am Child 2 with PID %d. I was given the search range of %d-%d.\n", getpid(), r3, r4);

			int b;

			for(b = r3; b <= r4; b++)
			{
				int validate = checkPrime(b);

				if (validate == 1)
				{
						write(fd2[1], &b, sizeof(int));
				}
			}

			close(fd2[1]);
			exit(0);
		}

		// Fork for the third and final child
		int rc3 = fork();
	
		if(rc3 < 0)
		{
			fprintf(stderr, "Fork Failed!\n");
			exit(1);
		}
		else if (rc3 == 0)
		{
			close(fd2[0]);
			int r5 = atoi(argv[5]);
			int r6 = atoi(argv[6]);

			printf("I am Child 3 with PID %d. I was given the search range of %d-%d.\n", getpid(), r5, r6);

			int c;

			for(c = r5; c <= r6; c++)
			{	
				int validate = checkPrime(c);

				if (validate == 1)
				{
						write(fd3[1], &c, sizeof(int));
				}
			}

			close(fd3[1]);
		}
		// Parent Logic
		else
		{
			// Read the values from all pipes, printing out the values and getting a final count of how many prime numbers.
			// Print out Child 1 Numbers
			close(fd1[1]);
			printf("This is the Parent again, and I received the following prime numbers from Child 1: ");

			int value1 = 0;
			while (read(fd1[0], &value1, sizeof(int)) > 0)
			{
				printf("%d ", value1);
				finalCount++;
			}

			printf("\n");
			close(fd1[0]);

			// Print out Child 2 Numbers
			close(fd2[1]);
			printf("This is the Parent again, and I received the following prime numbers from Child 2: ");

			int value2 = 0;
			while (read(fd2[0], &value2, sizeof(int)) > 0)
			{
				printf("%d ", value2);
				finalCount++;
			}

			printf("\n");
			close(fd2[0]);

			// Print out Child 3 Numbers
			close(fd3[1]);
			printf("This is the Parent again, and I received the following prime numbers from Child 3: ");

			int value3 = 0;
			while (read(fd3[0], &value3, sizeof(int)) > 0)
			{
				printf("%d ", value3);
				finalCount++;
			}

			printf("\n");
			close(fd3[0]);

			// Print out the total found prime numbers
			printf("Total number of Prime Numbers: %d.\n", finalCount);

		}	
		
	}
	// Case to handle if the user passes in an unepected amount of arguments
	else
	{
		fprintf(stderr, "Incorrect amount of arguments provided.\n");
		exit(1);
	}

	return 0;

}
