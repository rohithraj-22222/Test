#pragma once
#include<iostream>
#include<vector>
#include<ranges>
#include<numeric>
#include<random>


// input stream/ output stream : 

void arr_O( std::vector<int> & arr )
{
	size_t n = arr.size();

	std::cout << "ARRAY : ";

	for(int i = 0 ; i < n ; i++)
	{ 
		std::cout << arr[i] << " ";
	}
	std::cout << "\n\n";
	return;
}

std::vector<int> random_vec()
{	
	
	std::random_device rd;
	std::mt19937 gen(rd());

	std::cout << "Range of numbers : lower bound (-ve) : upper bound (+ve) : ";

	int lb = -50, ub = 50;
	std::cin >> lb;
	std::cout << " : ";
	std::cin >> ub;

	if (lb > ub)
		std::swap(lb, ub);

	std::vector<int> arr(ub - lb + 1);
	std::iota(arr.begin(), arr.end(), lb);
	std::ranges::shuffle(arr, gen);

	std::cout << "\n\n";

	arr_O(arr);

	return arr;
}


void SORT_BUBBLE( std::vector<int> & arr , bool d = false)
{
	size_t  n = arr.size();
	bool swaped;

	if (d) {

		for (int i = 0; i < n; i++) {
			swaped = false;
			for (int j = 0; j < n - 1 - i; j++)
			{
				if (arr[j] < arr[j + 1])
				{
					int temp = arr[j];
					arr[j] = arr[j + 1];
					arr[j + 1] = temp;

					swaped = true;
				}
			}
			if (!swaped) break;
		}
	}
	else 
	{
		for (int i = 0; i < n; i++) {
			swaped = false;
			for (int j = 0; j < n - 1 - i; j++)
			{
				if (arr[j] > arr[j + 1])
				{
					int temp = arr[j];
					arr[j] = arr[j + 1];
					arr[j + 1] = temp;

					swaped = true;
				}
			}
			if (!swaped) break;
		}
	}

	arr_O(arr);

	return ;
} 

void SORT_SELECTION(std::vector<int>& arr, bool d = false) {

	size_t n = arr.size();


	if (d)
	{
		for (int i = 0; i < n; i++) {
			int m_indx = i;
			for (int j = i + 1; j < n; j++) {
				if (arr[j] > arr[m_indx])
					m_indx = j;
			}
			int temp = arr[i];
			arr[i] = arr[m_indx];
			arr[m_indx] = temp;
		}
	}
	else
	{
		for (int i = 0; i < n; i++) {
			int m_indx = i;
			for (int j = i + 1; j < n; j++) {
				if (arr[j] < arr[m_indx])
					m_indx = j;
			}
			int temp = arr[i];
			arr[i] = arr[m_indx];
			arr[m_indx] = temp;
		}
	}

	arr_O(arr);

	return;
}

void SORT_INSERTION( std::vector<int> & arr , bool d = false)
{
	size_t n = arr.size();
	int key = 0;

	if (d)
	{
		for (int i = 1; i < n; i++)
		{
			key = arr[i];
			int j = i - 1;

			while (j >= 0 && arr[j] < key)
			{
				arr[j + 1] = arr[j];
				j--;
			}
			arr[j + 1] = key;
		}
	}
	else
	{
		for (int i = 1; i < n; i++)
		{
			key = arr[i];
			int j = i - 1;

			while (j >= 0 && arr[j] > key)
			{
				arr[j + 1] = arr[j];
				j--;
			}
			arr[j + 1] = key;
		}
	}
	std::cout << " -- -- COMPLETE -- -- ";
	arr_O(arr);
	return;
}

void SORT_COUNTING(std::vector<int>& arr ) {
	if (arr.empty()) return;

	int max_val = *std::max_element(arr.begin(), arr.end());

	std::vector<size_t> count(max_val + 1, 0);
	std::vector<int> arr1(arr.size());
	
	for (size_t i = 0; i < arr.size(); i++) {		// for(int num : arr) { count[num]++; }
		count[arr[i]]++;
	}

	for (size_t i = 1; i < count.size(); ++i) {
		count[i] += count[i - 1];
	}

	for (auto it = arr.begin(); it != arr.end(); it++) {
		int num = *it;
		arr1[count[num] - 1] = num;
		count[num]--;
	}

	arr_O(arr);
	std::cout << std::endl;
	arr_O(arr1);

	return;
}

