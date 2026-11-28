#pragma once

#include <string>

namespace StudentRecordsCore {

struct Student {
	int id = 0;
	std::string firstName;
	std::string middleInitial;
	std::string lastName;
	std::string course;
	double gpa = 0.0;
};

struct Node {
	Student data;
	Node* next;

	explicit Node(const Student& student) : data(student), next(nullptr) {}
};

struct StackNode {
	Student data;
	StackNode* next;

	explicit StackNode(const Student& student) : data(student), next(nullptr) {}
};

struct QueueNode {
	Student data;
	QueueNode* next;

	explicit QueueNode(const Student& student) : data(student), next(nullptr) {}
};

class DataStore {
public:
	// HEAD: first node in the singly linked student list; table traversal starts here.
	Node* head;
	// TOP: newest node in the deleted-student stack; table traversal starts here.
	StackNode* stackTop;
	// FRONT: first student to remove from the queue; queue table traversal starts here.
	QueueNode* frontNode;
	// REAR: last node in the queue; new students are appended after this node.
	QueueNode* rearNode;

	DataStore() noexcept
		: head(nullptr), stackTop(nullptr), frontNode(nullptr), rearNode(nullptr) {}

	DataStore(const DataStore&) = delete;
	DataStore& operator=(const DataStore&) = delete;

	~DataStore() {
		clear();
	}

	Node* findStudent(int id) noexcept {
		Node* current = head;
		while (current != nullptr) {
			if (current->data.id == id) {
				return current;
			}
			current = current->next;
		}
		return nullptr;
	}

	int countStudents() const noexcept {
		int count = 0;
		const Node* current = head;
		while (current != nullptr) {
			++count;
			current = current->next;
		}
		return count;
	}

	void clear() noexcept {
		while (head != nullptr) {
			Node* current = head;
			head = head->next;
			delete current;
		}

		while (stackTop != nullptr) {
			StackNode* current = stackTop;
			stackTop = stackTop->next;
			delete current;
		}

		while (frontNode != nullptr) {
			QueueNode* current = frontNode;
			frontNode = frontNode->next;
			delete current;
		}

		rearNode = nullptr;
	}
};

}
