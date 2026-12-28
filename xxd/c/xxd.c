#include <stdio.h>

int main(int argc, char *argv[])
{
	for (int i = 1; i < argc; i++)
	{
		if(argv[i][0] == '-')
		{
			char *flag = argv[i];
			if(i + 1 < argc && argv[i + 1][0] != '-') 
			{
				printf("Flag: %-15s | Value: %s\n", flag, argv[i +1]);
			}
				
		}
		
	}

	return 0;
}
