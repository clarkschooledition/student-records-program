#pragma once

#include "Common.h"
#include <utility>

namespace StudentRecordsCore {

inline Student* createArray(const DataStore& store, int& count) {
	count = store.countStudents();
	if (count == 0) {
		return nullptr;
	}

	Student* students = new Student[count];
	const Node* current = store.head;
	for (int i = 0; i < count; ++i) {
		students[i] = current->data;
		current = current->next;
	}
	return students;
}

inline bool compareStudents(const Student& first, const Student& second, int criteria) {
	switch (criteria) {
	case 1:
		return first.id > second.id;
	case 2:
		return first.lastName > second.lastName;
	case 3:
		return first.gpa < second.gpa;
	default:
		return false;
	}
}

inline void bubbleSort(Student arr[], int count, int criteria) {
	for (int i = 0; i < count - 1; ++i) {
		for (int j = 0; j < count - i - 1; ++j) {
			if (compareStudents(arr[j], arr[j + 1], criteria)) {
				std::swap(arr[j], arr[j + 1]);
			}
		}
	}
}

inline void selectionSort(Student arr[], int count, int criteria) {
	for (int i = 0; i < count - 1; ++i) {
		int minIndex = i;
		for (int j = i + 1; j < count; ++j) {
			if (compareStudents(arr[minIndex], arr[j], criteria)) {
				minIndex = j;
			}
		}
		if (minIndex != i) {
			std::swap(arr[i], arr[minIndex]);
		}
	}
}

inline void mergeSortRecursive(Student arr[], Student temp[], int left, int right, int criteria) {
	if (left >= right) {
		return;
	}

	const int middle = left + (right - left) / 2;
	mergeSortRecursive(arr, temp, left, middle, criteria);
	mergeSortRecursive(arr, temp, middle + 1, right, criteria);

	int leftIndex = left;
	int rightIndex = middle + 1;
	int tempIndex = left;
	while (leftIndex <= middle && rightIndex <= right) {
		if (!compareStudents(arr[leftIndex], arr[rightIndex], criteria)) {
			temp[tempIndex++] = arr[leftIndex++];
		}
		else {
			temp[tempIndex++] = arr[rightIndex++];
		}
	}
	while (leftIndex <= middle) {
		temp[tempIndex++] = arr[leftIndex++];
	}
	while (rightIndex <= right) {
		temp[tempIndex++] = arr[rightIndex++];
	}
	for (int i = left; i <= right; ++i) {
		arr[i] = temp[i];
	}
}

inline void mergeSort(Student arr[], int count, int criteria) {
	if (count < 2) {
		return;
	}
	Student* temp = new Student[count];
	mergeSortRecursive(arr, temp, 0, count - 1, criteria);
	delete[] temp;
}

inline bool sortStudents(DataStore& store, int criteria, int algorithm) {
	int count = 0;
	Student* students = createArray(store, count);
	if (students == nullptr) {
		return false;
	}

	switch (algorithm) {
	case 1:
		bubbleSort(students, count, criteria);
		break;
	case 2:
		selectionSort(students, count, criteria);
		break;
	case 3:
		mergeSort(students, count, criteria);
		break;
	default:
		delete[] students;
		return false;
	}

	Node* current = store.head;
	for (int i = 0; i < count; ++i) {
		current->data = students[i];
		current = current->next;
	}
	delete[] students;
	return true;
}

}
