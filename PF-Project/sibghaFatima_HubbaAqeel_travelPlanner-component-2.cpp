
/* sibgha Fatima and Hubba Aqeel
 F26BSCS035, F26BSCS052 */

#include <iostream>
#include <string>
#include <cmath>
using namespace std;

int accommodation(int, int, int);
int food(int, int, int);
int transport(int, int);
int activities(int, int &, int &, int &, int &, int &);
int selectDestination();
int numberOfTravellers();
int duration();
int budget(int, int, int, int);
int userBudget();
void tripSummary(int, int, int, int, int, int, int, int, int, int, int, int, int, int);
void viewDestinations();
const int daysLimit = 30;
const int travellersLimit = 10;

int main()
{
	cout << "Welcome to the Travel Planner!" << endl;
	int travellers, userBudgetResult, choice, days, accommodationResult, foodResult, transportResult, activitiesResult, total, destinationResult; 
	do
	{
		int sightseeingSelected = 0, hikingSelected = 0, boatingSelected = 0, museumSelected = 0, adventureSelected = 0;
		cout << "select from the following options:" << endl; 
		cout << "1. Plan a trip" << endl;
		cout << "2. View available destinations" << endl;
		cout << "3. Exit" << endl;
		cin >> choice;
		switch (choice)
		{
		case 1:
			destinationResult=selectDestination();
			travellers = numberOfTravellers(); 
			days = duration();
			accommodationResult = accommodation(destinationResult, days, travellers);
			transportResult = transport(destinationResult, travellers);
			foodResult = food(destinationResult, days, travellers);
			activitiesResult = activities(travellers, sightseeingSelected, hikingSelected, boatingSelected, museumSelected, adventureSelected);
			userBudgetResult = userBudget();
			total= budget(accommodationResult, transportResult, foodResult, activitiesResult);
			tripSummary(accommodationResult, transportResult, foodResult, activitiesResult, travellers, days, destinationResult, total, userBudgetResult, sightseeingSelected, hikingSelected, boatingSelected, museumSelected, adventureSelected);
			break;
		case 2:
			viewDestinations();
			break;
		case 3:
			cout << "Exiting the Travel Planner." << endl;
			cout << "Thank you for using the Travel Planner!" << endl;
			exit(0);
			break;
		default:
			cout << "Invalid choice. Please try again." << endl;
			break;

		}
	} while (choice != 3);
}	
int selectDestination()      // this function lets the user choose a valid destination and returns its number.
{
	int destination;
	cout << "select from the following destinations:" << endl;
	cout << "No.  Destination    Accommodation (PKR/room/night)    Transport (PKR/person,return trip)    Food (PKR/person/day)" << endl;
	cout << "1.   Murree         9000                              4000                                  3000" << endl;
	cout << "2.   Hunza          12000                             15000                                 3000" << endl;
	cout << "3.   Swat           8000                              6000                                  2000" << endl;
	cout << "4.   Naran          10000                             8000                                  2500" << endl;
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
	while (travellers<=0 || travellers>travellersLimit)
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
	while (days<=0 || days>daysLimit)
	{
		cout << "Invalid input. Please enter valid number of days: ";
		cin >> days;
	}
	return days;
}
int accommodation(int destination, int days, int travellers)        // this function calculates accommodation cost using the selected destination, days, and travellers.
{
	int accommodationCost = 0, accommodationRate = 0, nights, rooms;
	rooms=ceil(travellers/2.0);
	nights = days - 1;
	if (destination==1)
		accommodationRate = 9000;
	else if (destination==2)
		accommodationRate = 12000;
	else if (destination==3)
		accommodationRate = 8000;
	else if (destination==4)
		accommodationRate = 10000;
	accommodationCost = accommodationRate * nights * rooms;
	return accommodationCost;
}
int food(int destination,int days, int travellers)        // this function calculates food cost using the selected destination, days, and travellers.
{
	int foodCost = 0, foodRate = 0;
	if (destination==1)
		foodRate = 3000;
	else if (destination == 2)
		foodRate = 3000;
	else if (destination == 3)
		foodRate = 2000;
	else if (destination == 4)
		foodRate = 2500;	
	foodCost = foodRate * days * travellers;
	return foodCost;
}
int transport(int destination,int travellers)         // this function calculates transport cost using the selected destination and number of travellers.
{
	int transportCost = 0, transportRate = 0;
	if (destination == 1)
		transportRate = 4000;
	else if (destination == 2)
		transportRate = 15000;
	else if (destination == 3)
		transportRate = 6000;
	else if (destination == 4)
		transportRate = 8000;	
	transportCost = transportRate * travellers;
	return transportCost;
}
int activities(int travellers, int &sightseeingSelected, int &hikingSelected, int &boatingSelected, int &museumSelected, int &adventureSelected)         // this function lets the user select activities, prevents duplicate selections, and returns their total cost.
{
	int activities, activitiesPrices = 0, activitiesCost = 0, sightseeing = 600, hiking = 1200, boating = 1100, museum = 350, adventure = 1800;
	do
	{
		cout << "choose the activities you would like to do during your trip:" << endl;
		cout << "No.  Activity      Price(PKR / person)" << endl;
		cout << "1.   Sightseeing   600" << endl;
		cout << "2.   Hiking        1200" << endl;
		cout << "3.   Boating       1100" << endl;
		cout << "4.   Museum        350" << endl;
		cout << "5.   Adventure     1800" << endl;
		cout << "press 0 to exit" << endl;
		cin >> activities;
		switch (activities)
			
		{
		case 0:
			cout << "Exiting activities selection." << endl;
			break;
		case 1:
			if (sightseeingSelected == 0)
			{
				activitiesPrices = activitiesPrices + sightseeing;
			    sightseeingSelected++;
			}
			else
				cout << "already added, select another activity" << endl;
			break;
		case 2:
			if (hikingSelected == 0)
			{
				activitiesPrices = activitiesPrices + hiking;
				hikingSelected++;
			}
			else
				cout << "already added, select another activity" << endl;
			break;
		case 3:
			if (boatingSelected == 0)
			{
				activitiesPrices = activitiesPrices + boating;
				boatingSelected++;
			}
			else
				cout << "already added, select another activity" << endl;
			break;
		case 4:
			if (museumSelected == 0)
			{
				activitiesPrices = activitiesPrices + museum;
				museumSelected++;
			}
			else
				cout << "already added, select another activity" << endl;
			break;
		case 5:
			if (adventureSelected == 0)
			{
				activitiesPrices = activitiesPrices + adventure;
				adventureSelected++;
			}
			else
				cout << "already added, select another activity" << endl;
		default:
			cout << "Invalid choice. Please try again." << endl;
			break;
		}
	}
	while (activities != 0);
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
void tripSummary(int cost1, int cost2, int cost3, int cost4, int travellers,int days, int destination, int total, int userBudget, int sightseeingSelected, int hikingSelected, int boatingSelected, int museumSelected, int adventureSelected)      // this function displays the trip summary, selected activities, costs, and whether the total is within budget.   
{   
	string destinationName;
	if (destination == 1)
		destinationName = "Murree";
	else if (destination == 2)
		destinationName = "Hunza";
	else if (destination == 3)
		destinationName = "Sawat";
	else
		destinationName = "Naran";
       
	cout << "trip summary:" << endl;
	cout << "destination: " << destinationName << endl;
	cout << "number of travellers: " << travellers << endl;
	cout << "duration: " << days << endl;
	cout << "activities: ";
	if (sightseeingSelected == 1)
		cout << "sightseeing ";
	if (hikingSelected == 1)
		cout << "hiking ";
	if (boatingSelected == 1)
		cout << "boating ";
	if (museumSelected == 1)
		cout << "museum ";
	if (adventureSelected == 1)
		cout << "adventure";
	if (sightseeingSelected == 0 && hikingSelected == 0 && boatingSelected == 0 && museumSelected == 0 && adventureSelected == 0)
		cout << "None";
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
void viewDestinations()     // this function displays the available destinations and their rates.
{
	cout << "There are following options available:" << endl << endl;
	cout << "No.  Destination    Accommodation (PKR/room/night)    Transport (PKR/person,return trip)    Food (PKR/person/day)" << endl;
	cout << "1.   Murree         9000                              4000                                  3000" << endl;
	cout << "2.   Hunza          12000                             15000                                 3000" << endl;
	cout << "3.   Swat           8000                              6000                                  2000" << endl;
	cout << "4.   Naran          10000                             8000                                  2500" << endl;
}