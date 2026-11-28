#pragma once

#include "Common.h"
#include <vector>

namespace StudentRecordsCore {

inline bool enqueueStudent(DataStore& store, int id) {
	Node* student = store.findStudent(id);
	if (student == nullptr) {
		return false;
	}

	QueueNode* newNode = new QueueNode(student->data);
	// QUEUE REAR/FRONT: an empty queue makes the new node both rear and front.
	if (store.rearNode == nullptr) {
		store.frontNode = store.rearNode = newNode;
	}
	else {
		// QUEUE REAR: append after the current rear and make the new node the new rear.
		store.rearNode->next = newNode;
		store.rearNode = newNode;
	}

	return true;
}

inline bool dequeueStudent(DataStore& store, Student* removedStudent = nullptr) {
	if (store.frontNode == nullptr) {
		return false;
	}

	QueueNode* node = store.frontNode;
	if (removedStudent != nullptr) {
		*removedStudent = node->data;
	}
	store.frontNode = node->next;
	if (store.frontNode == nullptr) {
		store.rearNode = nullptr;
	}
	delete node;
	return true;
}

inline std::vector<Student> getQueuedStudents(const DataStore& store) {
	std::vector<Student> students;
	// QUEUE FRONT: traversal of the queue table starts at the next student to be served.
	const QueueNode* current = store.frontNode;
	while (current != nullptr) {
		students.push_back(current->data);
		current = current->next;
	}
	return students;
}

}
