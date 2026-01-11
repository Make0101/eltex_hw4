#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

enum tasks {
	exitTask,
	addUser,
	dropUser,
	searchUser,
	showAll
};

enum abonentFields {
	name = 1,
	secondName,
	phone,
	Id //uses only for drop user function by hard target
};

struct abonent {
	char name[10];
	char second_name[10];
	char tel[10];
};

#define ARR_SIZE 100
struct abonent userArr[ARR_SIZE];
short userCount = 0;

bool isValidInput(const char* format, int* input)
{
	if (1 != scanf_s(format, input))
	{
		printf("%s\n", "Invalid input!");
		return false;
	}
	return true;
}

bool isValidInputEx(const char* format, char* input, int size)
{
	if (1 != scanf_s(format, input, size))
	{
		printf("%s\n", "Invalid input!");
		return false;
	}
	return true;
}

short printMenu()
{
	int taskNum;
	system("cls");
	puts("");
	puts("1. Add user.\0");
	puts("2. Drop user.\0");
	puts("3. Search user.\0");
	puts("4. Show all users.\0");
	puts("0. Exiting the program\0");
	puts("\nEnter the task item number: \0");

	if (1 != scanf_s("%d", &taskNum))
	{
		return 9;
	}
	return taskNum;
}

int getNearestFreeIndex()
{
	for (size_t i = 0; i < ARR_SIZE; i++)
	{
		if (userArr[i].tel[0] == '\0')
		{
			return i;
		}
	}

}

int searchFunc(int answer)
{
	puts("Enter search data: ");
	char str[10];
	if (!isValidInputEx("%s", str, _countof(str)))
	{
		return -1;
	}

	for (size_t i = 0; i < ARR_SIZE; i++)
	{
		switch (answer)
		{
		case name:
		{
			if (userArr[i].name[0] != '\0' && strcmp(userArr[i].name, str) == 0)
			{
				return i;
			}
		}
		break;

		case secondName:
			if (userArr[i].second_name[0] != '\0' && strcmp(userArr[i].second_name, str) == 0)
			{
				return i;
			}
			break;

		case phone:
			if (userArr[i].tel[0] != '\0' && strcmp(userArr[i].tel, str) == 0)
			{
				return i;
			}
			break;

		default:
			break;
		}
	}
	return -1;
}

void addUserFunc()
{
	if (userCount > 99)
	{
		puts("You need to drop users. The user storage is already full.\0");
		return;
	}

	int freeIndex = getNearestFreeIndex();

	puts("Enter the user name:\0");
	if (!isValidInputEx("%s", userArr[freeIndex].name, _countof(userArr[freeIndex].name)))
	{
		return;
	}

	puts("Enter the user second name:\0");
	if (!isValidInputEx("%s", userArr[freeIndex].second_name, _countof(userArr[freeIndex].second_name)))
	{
		return;
	}

	puts("Enter the user phone:\0");
	if (!isValidInputEx("%s", userArr[freeIndex].tel, _countof(userArr[freeIndex].tel)))
	{
		return;
	}
	userCount++;
}

void dropUserFunc()
{
	if (userCount < 1)
	{
		puts("The user storage is empty, firstly add some users.\0");
		return;
	}

	printf("%s\n%s\n%s\n%s\n%s\n", "Drop user by:", "1. Name", "2. Second name", "3. Phone", "4. Id");
	int answer = 0;
	if (!isValidInput("%hd", &answer))
	{
		return;
	}

	int indexOfUser = -1;
	if (answer > 0 && answer < 4)
	{
		indexOfUser = searchFunc(answer);
	}
	else if (answer == 4)
	{
		puts("Enter search data: ");
		if (!isValidInput("%d", &indexOfUser))
		{
			return;
		}
	}
	else
	{
		printf("%s\n", "Invalid input!");
		return;
	}

	if (indexOfUser != -1)
	{
		userArr[indexOfUser].name[0] = '\0';
		userArr[indexOfUser].second_name[0] = '\0';
		userArr[indexOfUser].tel[0] = '\0';
		userCount--;
		puts("The user was deleted.\0");
		return;
	}

	puts("User not found by name, second name or phone");
}

void searchUserFunc()
{
	printf("%s\n%s\n%s\n%s\n", "Search user by:", "1. Name", "2. Second name", "3. Phone");
	int answer = 0;
	if (!isValidInput("%hd", &answer) || answer < 1 || answer > 3)
	{
		return;
	}

	int indexOfUser = searchFunc(answer);
	if (indexOfUser == -1)
	{
		puts("User not found by name, second name or phone");
		return;
	}
	printf("%s%d\n%s%s\n%s%s\n%s%s\n", "User id ", indexOfUser, " Name ", userArr[indexOfUser].name, "Second name ", userArr[indexOfUser].second_name, "Phone", userArr[indexOfUser].tel);
}

void showAllFunc()
{
	for (size_t i = 0; i < ARR_SIZE; i++)
	{
		if (userArr[i].tel[0] != '\0')
		{
			printf("%s%d\n%s%s\n%s%s\n%s%s\n\n", "User id ", i, "Name ", userArr[i].name, "Second name ", userArr[i].second_name, "Phone ", userArr[i].tel);
		}
	}
}

int main() {
	int taskNum = printMenu();

	while (taskNum != exitTask)
	{
		switch (taskNum)
		{
		case addUser:
			addUserFunc();
			system("pause");
			taskNum = printMenu();
			break;

		case dropUser:
			dropUserFunc();
			system("pause");
			taskNum = printMenu();
			break;

		case searchUser:
			searchUserFunc();
			system("pause");
			taskNum = printMenu();
			break;

		case showAll:
			showAllFunc();
			system("pause");
			taskNum = printMenu();
			break;

		case exitTask:
			taskNum = 0;
			break;

		default:
			taskNum = printMenu();
			break;
		}
	}
	return 0;
}