// ConsoleApplication11.cpp : This file contains the 'main' function. Program execution begins and ends there.
//



#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
using namespace std;

const int SIZE_1 = 4;
const int SIZE_2 = 5;
const int ROWS = 4, COLS = 5;
int accommodation(int, int, int, int[], int);
int food(int, int, int, int[], int);
int transport(int, int, int[], int);
int activities(int, int, int[], int, string[], int[][COLS], int);
int selectDestination(string[], int);
int numberOfTravellers();
int duration();
int budget(int, int, int, int);
int userBudget();
void tripSummary(int, int, string[], int[], string[], int, int, int, int, int, int, int, int, int);
void viewDestinations(string[], int, int[], int[], int[]);
int linearSearch(string[], int, string);
const int daysLimit = 30;
const int travellersLimit = 10;

int main()
{
	string destinationNames[SIZE_1] = { "Murree", "Hunza", "Swat", "Naran" };
	int accommodationRates[SIZE_1] = { 9000, 12000, 8000, 10000 };
	int transportRates[SIZE_1] = { 4000, 15000, 6000, 8000 };
	int foodRates[SIZE_1] = { 3000, 3000, 2000, 2500 };
	string activityNames[SIZE_2] = { "Sightseeing", "Hiking", "Boating", "Museum", "Adventure" };
	int activityCost[ROWS][COLS] = { { 500, 1000, 800, 300, 1500 },{ 700, 1200, 1500, 400, 2000 },{ 400, 900, 1000, 350, 1800 },{ 600, 1500, 1200, 300, 2200 } };
	int selected[SIZE_2] = { 0, 0, 0, 0, 0 };
	cout << "Welcome to the Travel Planner!" << endl;
	int travellers, userBudgetResult, choice, days, accommodationResult, foodResult, transportResult, activitiesResult, total, destinationResult;
	do
	{
		cout << "select from the following options:" << endl;
		cout << "1. Plan a trip" << endl;
		cout << "2. View available destinations" << endl;
		cout << "3. Lookup activity cost" << endl;
		cout << "4. Exit" << endl;
		cin >> choice;
		switch (choice)
		{
		case 1:
			destinationResult = selectDestination(destinationNames, SIZE_1);
			travellers = numberOfTravellers();
			days = duration();
			accommodationResult = accommodation(destinationResult, days, travellers, accommodationRates, SIZE_1);
			transportResult = transport(destinationResult, travellers, transportRates, SIZE_1);
			foodResult = food(destinationResult, days, travellers, foodRates, SIZE_1);
			activitiesResult = activities(destinationResult, travellers, selected, SIZE_2, activityNames, activityCost, ROWS);
			userBudgetResult = userBudget();
			total = budget(accommodationResult, transportResult, foodResult, activitiesResult);
			tripSummary(SIZE_1, SIZE_2, activityNames, selected, destinationNames, accommodationResult, transportResult, foodResult, activitiesResult, travellers, days, destinationResult, total, userBudgetResult);
			break;
		case 2:
			viewDestinations(destinationNames, SIZE_1, accommodationRates, transportRates, foodRates);
			break;
		case 3:
		{
			string destinationName, activityName;
			int destinationIndex, activityIndex;
			cout << "enter a destination name: ";
			cin >> destinationName;
			cout << "enter an activity: ";
			cin >> activityName;
			destinationIndex = linearSearch(destinationNames, SIZE_1, destinationName);
			activityIndex = linearSearch(activityNames, SIZE_2, activityName);
			if (destinationIndex == -1)
				cout << "destination not found" << endl;
			if (activityIndex == -1)
				cout << "activity not found" << endl;
			if (destinationIndex != -1 && activityIndex != -1)
				cout << "PKR " << activityCost[destinationIndex][activityIndex] << " per person" << endl;
		}
		break;
		case 4:
			cout << "Exiting the Travel Planner." << endl;
			cout << "Thank you for using the Travel Planner!" << endl;
			exit(0);
			break;
		default:
			cout << "Invalid choice. Please try again." << endl;
			break;
		}
	} while (choice != 4); 
}
	int selectDestination(string destinationNames[], int SIZE_1)      // this function lets the user choose a valid destination and returns its number.
	{
		int destination;
		cout << "select from the following destinations:" << endl;
		for (int i = 0; i < 4; i++)
		{
			cout << (i + 1) << "." << destinationNames[i] << endl;
		}
		cin >> destination;
		while (destination < 1 || destination > 4)
		{
			cout << "Invalid input. Please select a valid destination: ";
			cin >> destination;
		}
		return destination;
	}
	int numberOfTravellers()      // this function gets the number of travellers from the user and checks that it is within the allowed range.
	{
		int travellers;
		cout << "Enter the number of travellers between 1-10: ";
		cin >> travellers;
		while (travellers <= 0 || travellers > travellersLimit)
		{
			cout << "Invalid input. Please enter valid number of travellers: ";
			cin >> travellers;
		}
		return travellers;
	}
	int duration()        // this function gets the trip duration from the user and checks that it is within the allowed range.
	{
		int days;
		cout << "enter the duration of your trip between 1-30 days: ";
		cin >> days;
		while (days <= 0 || days > daysLimit)
		{
			cout << "Invalid input. Please enter valid number of days: ";
			cin >> days;
		}
		return days;
	}
	int accommodation(int destination, int days, int travellers, int accommodationRates[], int SIZE_1)        // this function calculates accommodation cost using the selected destination, days, and travellers.
	{
		int accommodationCost = 0, accommodationRate = 0, nights, rooms;
		rooms = ceil(travellers / 2.0);
		nights = days - 1;
		accommodationRate = accommodationRates[destination - 1];
		accommodationCost = accommodationRate * nights * rooms;
		return accommodationCost;
	}
	int food(int destination, int days, int travellers, int foodRates[], int SIZE_1)        // this function calculates food cost using the selected destination, days, and travellers.
	{
		int foodCost = 0, foodRate = 0;
		foodRate = foodRates[destination - 1];
		foodCost = foodRate * days * travellers;
		return foodCost;
	}
	int transport(int destination, int travellers, int transportRates[], int SIZE_1)         // this function calculates transport cost using the selected destination and number of travellers.
	{
		int transportCost = 0, transportRate = 0;
		transportRate = transportRates[destination - 1];
		transportCost = transportRate * travellers;
		return transportCost;
	}
	int activities(int destination, int travellers, int selected[], int SIZE_2, string activityNames[], int activityCost[][COLS], int ROWS)         // this function lets the user select activities, prevents duplicate selections, and returns their total cost.
	{
		int activities, activitiesPrices = 0, activitiesCost = 0;
		do
		{
			cout << "choose the activities you would like to do during your trip:" << endl;
			for (int i = 0; i < 5; i++)
			{
				cout << (i + 1) << "." << activityNames[i] << "   PKR " << activityCost[destination - 1][i] << endl;
			}
			cin >> activities;
			switch (activities)
			{
			case 0:
				cout << "Exiting activities selection." << endl;
				break;
			case 1:
				if (selected[activities - 1] == 0)
				{
					activitiesPrices = activitiesPrices + activityCost[destination - 1][activities - 1];
					selected[activities - 1] = 1;
				}
				else
					cout << "already added, select another activity" << endl;
				break;
			case 2:
				if (selected[activities - 1] == 0)
				{
					activitiesPrices = activitiesPrices + activityCost[destination - 1][activities - 1];
					selected[activities - 1] = 1;
				}
				else
					cout << "already added, select another activity" << endl;
				break;
			case 3:
				if (selected[activities - 1] == 0)
				{
					activitiesPrices = activitiesPrices + activityCost[destination - 1][activities - 1];
					selected[activities - 1] = 1;
				}
				else
					cout << "already added, select another activity" << endl;
				break;
			case 4:
				if (selected[activities - 1] == 0)
				{
					activitiesPrices = activitiesPrices + activityCost[destination - 1][activities - 1];
					selected[activities - 1] = 1;
				}
				else
					cout << "already added, select another activity" << endl;
				break;
			case 5:
				if (selected[activities - 1] == 0)
				{
					activitiesPrices = activitiesPrices + activityCost[destination - 1][activities - 1];
					selected[activities - 1] = 1;
				}
				else
					cout << "already added, select another activity" << endl;
			default:
				cout << "Invalid choice. Please try again." << endl;
				break;
			}
		} while (activities != 0);
		activitiesCost = activitiesPrices * travellers;
		return activitiesCost;
	}
	int userBudget()       // this function gets the user's budget, validate and return it.
	{
		int budget;
		cout << "Enter your budget for the trip: ";
		cin >> budget;
		while (budget <= 0)
		{
			cout << "Invalid input. Please enter a valid budget: ";
			cin >> budget;
		}
		return budget;
	}
	int budget(int cost1, int cost2, int cost3, int cost4)      // this function adds all the costs and returns the total.
	{
		int totalCost = 0;
		totalCost = cost1 + cost2 + cost3 + cost4;
		return totalCost;
	}
	void tripSummary(int SIZE_1, int SIZE_2, string activityNames[], int selected[], string destinationNames[], int cost1, int cost2, int cost3, int cost4, int travellers, int days, int destination, int total, int userBudget)      // this function displays the trip summary, selected activities, costs, and whether the total is within budget.   
	{
		string destinationName;
		destinationName = destinationNames[destination - 1];
		cout << "trip summary:" << endl;
		cout << "destination: " << destinationName << endl;
		cout << "number of travellers: " << travellers << endl;
		cout << "duration: " << days << endl;
		cout << "activities: ";
		for (int i = 0; i < 5; i++)
		{
			if (selected[i] == 1)
				cout << activityNames[i] << "  ";	    
		}
		if (selected[0] == 0 && selected[1] == 0 && selected[2] == 0 && selected[3] == 0 && selected[4] == 0)
			cout << "none";
		cout << endl;
		cout << "accommodation cost: PKR " << cost1 << endl;
		cout << "transport cost: PKR " << cost2 << endl;
		cout << "food cost: PKR " << cost3 << endl;
		cout << "activities cost: PKR " << cost4 << endl;
		cout << "total estimated cost of the trip: PKR " << total << endl;
		cout << "your budget: PKR " << userBudget << endl;
		if (total <= userBudget)
			cout << "WITHIN BUDGET - remaining PKR " << userBudget - total << endl;
		else
			cout << "OVER BUDGET - exceeded by PKR " << total - userBudget << endl;
	}
	void viewDestinations(string destinationNames[], int SIZE_1, int accommodationRates[], int transportRates[], int foodRates[])     // this function displays the available destinations and their rates.
	{
		cout << "There are following options available:" << endl << endl;
		cout << "Destination   accommodation rate   transport rate   food rate" << endl;
		for (int row= 0; row < SIZE_1; row++)
		{
			cout << (row + 1) << "." << destinationNames[row] << "        ";
			cout << "Rs." << accommodationRates[row] << "               ";
			cout << "Rs." << transportRates[row] << "         ";
			cout << "Rs." << foodRates[row];
			cout << endl;
		}
	}
	int linearSearch(string array[], int size, string name)
	{
		int i = 0;
		bool found = false;
		while (i < size && found == false)
		{
			if (array[i] == name)
				found = true;
			else
				i++;
		}
		if (found == true)
			return i;
		else
			return -1;
	}

