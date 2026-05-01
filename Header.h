//#pragma once
//#include <iostream>
//#include <ctime>
//#include <fstream>
//using namespace std;
//
//// Forward declarations
//class FileMetadata;
//class FileVersion;
//class Snapshot;
//
//// comparison of string
//string toLowerCase(string str) {
//	for (int i = 0; str[i] != 0; i++) {
//		if (str[i] >= 'A' && str[i] <= 'Z') {
//			str[i] += 32;
//		}
//	}
//	return str;
//}
//
//bool compare(string str1, string str2) {
//	string newStr1 = toLowerCase(str1);
//	string newStr2 = toLowerCase(str2);
//
//	for (int i = 0; newStr1[i] != 0; i++) {
//		if (newStr1[i] == newStr2[0]) {
//			bool match = true;
//			for (int j = 0; newStr2[j] != 0; j++) {
//				if (newStr1[i + j] == 0) {
//					match = false;
//					break;
//				}
//				if (newStr1[j + i] != newStr2[j]) {
//					match = false;
//					break;
//				}
//			}
//			if (match)
//				return true;
//		}
//	}
//	return false;
//}
//
//// -------------- SearchResultNode ----------
//struct SearchResultNode {
//	string filename;
//	int versionNumber;
//
//	SearchResultNode() {
//		versionNumber = 0;
//		filename = "";
//	}
//};
//
//// ---------------- FileVersion (AVL key: timestamp) ----------------
//class FileVersion {
//private:
//	int getHeight(FileVersion* root) {
//		if (!root) return 0;
//		return root->height;
//	}
//
//	FileVersion* rightRotation(FileVersion* root) {
//		FileVersion* child = root->left;
//		FileVersion* childright = child->right;
//		child->right = root;
//		root->left = childright;
//
//		root->height = 1 + max(getHeight(root->left), getHeight(root->right));
//		child->height = 1 + max(getHeight(child->left), getHeight(child->right));
//
//		return child;
//	}
//
//	FileVersion* leftRotation(FileVersion* root) {
//		FileVersion* child = root->right;
//		FileVersion* childleft = child->left;
//		child->left = root;
//		root->right = childleft;
//
//		root->height = 1 + max(getHeight(root->left), getHeight(root->right));
//		child->height = 1 + max(getHeight(child->left), getHeight(child->right));
//
//		return child;
//	}
//
//public:
//	string filename;
//	string content;
//	int size;
//	long timestamp;
//	int versionNumber;
//	FileVersion* left;
//	FileVersion* right;
//	int height;
//
//	// Default Constructor
//	FileVersion() {
//		size = 0;
//		timestamp = 0;
//		versionNumber = 0;
//		height = 0;
//		left = right = nullptr;
//	}
//
//	// Constructor with FileMetadata - DECLARATION ONLY
//	FileVersion(FileMetadata*& file, string content);
//
//	FileVersion* versionChecker(FileVersion* root, int versionNo) {
//		if (!root) return nullptr;
//
//		if (root->versionNumber == versionNo)
//			return root;
//
//		FileVersion* left = versionChecker(root->left, versionNo);
//		if (left) return left;
//
//		return versionChecker(root->right, versionNo);
//	}
//
//	void versionPrinting(FileVersion* root) {
//		if (!root)
//			return;
//
//		versionPrinting(root->left);
//		cout << root->versionNumber << " " << root->timestamp << " " << root->size << endl;
//		versionPrinting(root->right);
//	}
//
//	void analyzer(FileVersion* root, int& sizeDiff) {
//		if (!root)
//			return;
//
//		cout << "Version " << root->versionNumber
//			<< " | Size: " << root->size
//			<< " | Diff: " << abs(sizeDiff - root->size)
//			<< " | " << root->timestamp
//			<< endl;
//		sizeDiff = root->size;
//
//		analyzer(root->right, sizeDiff);
//	}
//
//	//FileVersion* findVersion_closest(FileVersion* root, long timestamp, int& diff, FileVersion* current = nullptr) {
//	//	/*if (!root)
//	//		return current;
//
//	//	if (abs(root->timestamp - timestamp) < diff) {
//	//		diff = abs(root->timestamp - timestamp);
//	//		current = root;
//	//	}
//
//	//	FileVersion* x = findVersion_closest(root->left, timestamp, diff, current);
//	//	FileVersion* y = findVersion_closest(root->right, timestamp, diff, current);
//
//	//	if (x && y) {
//	//		return abs(x->timestamp - timestamp) < abs(y->timestamp - timestamp) ? x : y;
//	//	}
//	//	else if (x)
//	//		return x;
//	//	else
//	//		return y;*/
//
//	//	if (!root)
//	//		return current;
//
//	//	int currentDiff = abs(root->timestamp - timestamp);
//
//	//	if (currentDiff < diff) {
//	//		diff = currentDiff;
//	//		current = root;
//	//	}
//
//	//	// Traverse both subtrees
//	//	current = findVersion_closest(root->left, timestamp, diff, current);
//	//	current = findVersion_closest(root->right, timestamp, diff, current);
//
//	//	return current;
//	//}
//	
//
//	// Add this new function to find exact timestamp match
//	FileVersion* findVersion_exact(FileVersion* root, long timestamp) {
//		if (!root)
//			return nullptr;
//
//		if (timestamp < root->timestamp)
//			return findVersion_exact(root->left, timestamp);
//		else if (timestamp > root->timestamp)
//			return findVersion_exact(root->right, timestamp);
//		else
//			return root;  // Exact match found
//	}
//
//	// Keep this for fallback when exact match not found
//	FileVersion* findVersion_closest(FileVersion* root, long timestamp, int& diff, FileVersion* current = nullptr) {
//		if (!root)
//			return current;
//
//		int currentDiff = abs(root->timestamp - timestamp);
//
//		if (currentDiff < diff) {
//			diff = currentDiff;
//			current = root;
//		}
//
//		// Traverse both subtrees
//		current = findVersion_closest(root->left, timestamp, diff, current);
//		current = findVersion_closest(root->right, timestamp, diff, current);
//
//		return current;
//	}
//
//	void keywordChecker(FileVersion* root, SearchResultNode* arr, int& index, string keyword) {
//		if (!root)
//			return;
//
//		if (compare(root->content, keyword)) {
//			arr[index].filename = root->filename;
//			arr[index].versionNumber = root->versionNumber;
//			index++;
//		}
//
//		keywordChecker(root->left, arr, index, keyword);
//		keywordChecker(root->right, arr, index, keyword);
//	}
//
//	void insertVersion(FileVersion*& root, FileVersion* version) {
//		if (!root) {
//			root = version;
//			return;
//		}
//
//		if (version->timestamp < root->timestamp) {
//			insertVersion(root->left, version);
//		}
//		else if (version->timestamp > root->timestamp) {
//			insertVersion(root->right, version);
//		}
//		else {
//			return;
//		}
//
//		root->height = 1 + max(getHeight(root->left), getHeight(root->right));
//		int balanceFactor = getHeight(root->left) - getHeight(root->right);
//
//		if (balanceFactor > 1) {
//			if (root->left->timestamp > version->timestamp) {
//				root = rightRotation(root);
//			}
//			else if (root->left->timestamp < version->timestamp) {
//				root->left = leftRotation(root->left);
//				root = rightRotation(root);
//			}
//		}
//		else if (balanceFactor < -1) {
//			if (root->right->timestamp > version->timestamp) {
//				root->right = rightRotation(root->right);
//				root = leftRotation(root);
//			}
//			else if (root->right->timestamp < version->timestamp) {
//				root = leftRotation(root);
//			}
//		}
//	}
//
//
//};
//
//// ---------------- FileMetadata (BST key: filename) ----------------
//class FileMetadata {
//public:
//	int count;
//	string filename;
//	FileVersion* currentVersion;
//	FileVersion* versionRoot;
//	int totalVersions;
//	long lastModified;
//	int totalSize;
//	FileMetadata* left;
//	FileMetadata* right;
//	int height;
//
//	FileMetadata() {
//		count = 0;
//		currentVersion = versionRoot = nullptr;
//		totalVersions = 0;
//		totalSize = 0;
//		lastModified = 0;
//		left = right = nullptr;
//		height = 0;
//	}
//
//	FileMetadata(string file) {
//		filename = file;
//		currentVersion = versionRoot = nullptr;
//		totalSize = totalVersions = lastModified = 0;
//		left = right = nullptr;
//		count = 0;
//	}
//
//	int getHeight_meta(FileMetadata* root) {
//		if (!root)
//			return 0;
//
//		else return root->height;
//	}
//
//	/*void countFiles(FileMetadata* root, int& totalFile, int& totalSize, int& totalVersion, string& largest, int prev = 0) {
//		if (!root)
//			return;
//
//		totalFile++;
//		totalSize += root->totalSize;
//		totalVersion += root->totalVersions;
//
//		if (root->totalSize > prev) {
//			largest = root->filename;
//		}
//
//		countFiles(root->left, totalFile, totalSize, totalVersion, largest, root->totalSize);
//		countFiles(root->right, totalFile, totalSize, totalVersion, largest, root->totalSize);
//	}*/
//
//	void countFiles(FileMetadata* root, int& totalFile, int& totalSize, int& totalVersion, string& largest, int largestSize = 0) {
//		if (!root)
//			return;
//
//		totalFile++;
//		totalSize += root->totalSize;
//		totalVersion += root->totalVersions;
//
//		// Update largest if current file is bigger
//		if (root->totalSize > largestSize) {
//			largest = root->filename;
//			largestSize = root->totalSize;
//		}
//
//		// Pass the current largestSize to both children
//		countFiles(root->left, totalFile, totalSize, totalVersion, largest, largestSize);
//		countFiles(root->right, totalFile, totalSize, totalVersion, largest, largestSize);
//	}
//
//	FileMetadata* search(FileMetadata* root, string filename) {
//		if (!root)
//			return nullptr;
//
//		if (filename < root->filename) return search(root->left, filename);
//		else if (filename > root->filename) return search(root->right, filename);
//		else {
//			return root;
//		}
//	}
//
//	void insertMetaFile(FileMetadata*& root, FileMetadata* file, string content) {
//		if (!root) {
//			root = file;
//			root->count++;
//			FileVersion* version = new FileVersion(file, content);
//			file->currentVersion = version;
//
//			if (!root->versionRoot) {
//				root->versionRoot = version;
//				return;
//			}
//			else {
//				root->versionRoot->insertVersion(root->versionRoot, version);
//			}
//		}
//
//		if (file->filename > root->filename) {
//			insertMetaFile(root->right, file, content);
//		}
//		else if (file->filename < root->filename) {
//			insertMetaFile(root->left, file, content);
//		}
//		else {
//			commitChange(root, file->filename, content);
//			//return;
//		}
//
//
//		// Adjusting heihgt
//		root->height = 1 + max(getHeight_meta(root->left), getHeight_meta(root->right));
//	}
//
//	void commitChange(FileMetadata*& root, string fileName, string content) {
//		/*if (!root)
//			return;
//
//		if (fileName < root->filename) {
//			commitChange(root->left, fileName, content);
//		}
//		else if (fileName > root->filename) {
//			commitChange(root->right, fileName, content);
//		}
//		else {
//			FileVersion* version = new FileVersion(root, content);
//			root->currentVersion = version;
//
//			if (!root->versionRoot) {
//				root->versionRoot = version;
//			}
//			else {
//				root->versionRoot->insertVersion(versionRoot, version);
//			}
//			return;
//		}*/
//
//		if (!root)
//			return;
//
//		if (fileName < root->filename) {
//			commitChange(root->left, fileName, content);
//		}
//		else if (fileName > root->filename) {
//			commitChange(root->right, fileName, content);
//		}
//		else {
//			// We found the file node
//			FileVersion* version = new FileVersion(root, content);
//			root->currentVersion = version;
//
//			// ? FIX: Store version in this file's version tree, not the global root
//			if (!root->versionRoot) {
//				root->versionRoot = version;
//			}
//			else {
//				root->versionRoot->insertVersion(root->versionRoot, version);
//			}
//
//			return;
//		}
//	}
//
//	void searchPatten(FileMetadata* root, string*& strArr, int& index, string pattern) {
//		if (!root)
//			return;
//
//		if (compare(root->filename, pattern)) {
//			strArr[index++] = root->filename;
//		}
//
//		searchPatten(root->left, strArr, index, pattern);
//		searchPatten(root->right, strArr, index, pattern);
//	}
//
//	//void searchKeyword(FileMetadata* root, SearchResultNode* arr, int& index, string keyword) {
//	//	if (!root)
//	//		return;
//
//	//	root->versionRoot->keywordChecker(root->versionRoot, arr, index, keyword);
//	//	searchKeyword(root->left, arr, index, keyword);
//	//	searchKeyword(root->right, arr, index, keyword);
//	//}
//
//	void searchKeyword(FileMetadata* root, SearchResultNode* arr, int& index, string keyword) {
//		if (!root)
//			return;
//
//		// Search in left subtree first
//		searchKeyword(root->left, arr, index, keyword);
//
//		// Check versions in current file
//		root->versionRoot->keywordChecker(root->versionRoot, arr, index, keyword);
//
//		// Search in right subtree
//		searchKeyword(root->right, arr, index, keyword);
//	}
//
//	
//};
//
//// NOW define the FileVersion constructor that uses FileMetadata
//inline FileVersion::FileVersion(FileMetadata*& file, string content) {
//	this->filename = file->filename;
//	this->content = content;
//	this->size = int(content.size());
//	this->timestamp = static_cast<long>(time(nullptr));
//	this->versionNumber = file->totalVersions + 1;
//	this->height = 0;
//	left = right = nullptr;
//
//	file->lastModified = static_cast<long>(time(nullptr));
//	file->totalSize += this->size;
//	file->totalVersions++;
//}
//
//// ---------------- Snapshot ----------------
//class Snapshot {
//private:
//	FileVersion* versionCopy(FileVersion* root) {
//		if (!root)
//			return nullptr;
//
//		FileVersion* temp = new FileVersion();
//		temp->filename = root->filename;
//		temp->height = root->height;
//		temp->size = root->size;
//		temp->timestamp = root->timestamp;
//		temp->versionNumber = root->versionNumber;
//		temp->content = root->content;
//
//		temp->left = versionCopy(root->left);
//		temp->right = versionCopy(root->right);
//
//		return temp;
//	}
//
//	FileVersion* findVersion(FileVersion* root, long timeStamp) {
//		if (!root)
//			return nullptr;
//
//		if (timeStamp < root->timestamp) return findVersion(root->left, timeStamp);
//		else if (timeStamp > root->timestamp) return findVersion(root->right, timeStamp);
//		else
//			return root;
//	}
//
//	FileMetadata* copyTree(FileMetadata* root) {
//		if (!root)
//			return nullptr;
//
//		FileMetadata* temp = new FileMetadata(root->filename);
//		temp->count = root->count;
//		temp->lastModified = root->lastModified;
//		temp->totalSize = root->totalSize;
//		temp->totalVersions = root->totalVersions;
//		temp->versionRoot = versionCopy(root->versionRoot);
//		temp->currentVersion = findVersion(temp->versionRoot, root->currentVersion->timestamp);
//
//		temp->left = copyTree(root->left);
//		temp->right = copyTree(root->right);
//
//		return temp;
//	}
//
//public:
//	string name;
//	FileMetadata* metaRootCopy;
//	Snapshot* next;
//
//	Snapshot(string name, FileMetadata* root) {
//		this->name = name;
//		this->metaRootCopy = copyTree(root);
//		next = nullptr;
//	}
//
//	Snapshot* finder(Snapshot* root, string name) {
//		if (!root)
//			return nullptr;
//
//		Snapshot* ptr = root;
//		while (ptr && ptr->name != name) {
//			ptr = ptr->next;
//		}
//		return ptr;
//	}
//};
//
//// ---------------- VersionedFileSystem ----------------
//class VersionedFileSystem {
//public:
//	FileMetadata* fileIndexRoot;
//	Snapshot* snapshots;
//
//	VersionedFileSystem() {
//		fileIndexRoot = nullptr;
//		snapshots = nullptr;
//	}
//
//	void createFile(string filename, string content) {
//		FileMetadata* file = new FileMetadata(filename);
//
//		if (!fileIndexRoot) {
//			fileIndexRoot = file;
//			FileVersion* version = new FileVersion(fileIndexRoot, content);
//			file->currentVersion = version;
//			file->versionRoot = version;
//		}
//		else {
//			fileIndexRoot->insertMetaFile(fileIndexRoot, file, content);
//		}
//	}
//
//	void commitVersion(string filename, string newContent) {
//		/*if (!fileIndexRoot) {
//			cout << "Such file doesn't exist" << endl;
//			return;
//		}
//		else {
//			if (!fileIndexRoot->search(fileIndexRoot, filename)) {
//				cout << "Such file doesn't exist" << endl;
//				return;
//			}
//		}
//		fileIndexRoot->commitChange(fileIndexRoot, filename, newContent);*/
//
//		if (!fileIndexRoot) {
//			cout << "Such file doesn't exist" << endl;
//			return;
//		}
//
//		FileMetadata* found = fileIndexRoot->search(fileIndexRoot, filename);
//		if (!found) {
//			cout << "Such file doesn't exist" << endl;
//			return;
//		}
//
//		fileIndexRoot->commitChange(fileIndexRoot, filename, newContent);
//	}
//
//	void analyzeFileHistory(string filename) {
//		if (!fileIndexRoot) {
//			cout << "System contains no file" << endl;
//			return;
//		}
//
//		FileMetadata* file = findFile(filename);
//		if (!file) {
//			cout << "No file of such name exists." << endl;
//			return;
//		}
//		else {
//			cout << file->totalVersions << endl;
//			cout << file->totalSize << endl;
//
//			int sizeDiff = 0;
//			file->versionRoot->analyzer(file->versionRoot, sizeDiff);
//		}
//	}
//
//	void storageAnalysis() {
//		if (!fileIndexRoot) {
//			cout << "System is empty" << endl;
//			return;
//		}
//
//		int totalFiles = 0;
//		int totalVersion = 0;
//		int totalSize = 0;
//		string largestFile = fileIndexRoot->filename;
//
//		fileIndexRoot->countFiles(fileIndexRoot, totalFiles, totalSize, totalVersion, largestFile, fileIndexRoot->totalSize);
//
//		cout << "Total Files in the system : " << totalFiles << endl;
//		cout << "Total Versions in the system : " << totalVersion << endl;
//		cout << "Total size of the system : " << totalSize << endl;
//		cout << "Largest file in the system : " << largestFile << endl;
//		cout << "Height of the BST : " << fileIndexRoot->height << endl;
//	}
//
//	void createSnapshot(string snapshotName) {
//		if (!fileIndexRoot)
//			return;
//
//		if (!snapshots) {
//			snapshots = new Snapshot(snapshotName, fileIndexRoot);
//			return;
//		}
//
//		Snapshot* newSnap = new Snapshot(snapshotName, fileIndexRoot);
//		newSnap->next = snapshots;
//		snapshots = newSnap;
//	}
//
//	void restoreSnapshot(string snapshotName) {
//		if (!snapshots) {
//			cout << "No snapshots exist" << endl;
//			return;
//		}
//
//		Snapshot* toret = snapshots->finder(snapshots, snapshotName);
//		if (!toret) {
//			cout << "No snapshot with this name found." << endl;
//			return;
//		}
//
//		fileIndexRoot = toret->metaRootCopy;
//		return;
//	}
//
//	void printFileVersions(string filename) {
//		if (!fileIndexRoot) {
//			cout << "System is empty" << endl;
//			return;
//		}
//
//		FileMetadata* version = fileIndexRoot->search(fileIndexRoot, filename);
//		if (!version) {
//			cout << "No such file exists" << endl;
//			return;
//		}
//
//		version->versionRoot->versionPrinting(version->versionRoot);
//	}
//
//	void exportFile(string filename, int versionNo, const string& outFileName) {
//		if (!fileIndexRoot) {
//			cout << "The system is empty" << endl;
//			return;
//		}
//		FileMetadata* file = fileIndexRoot->search(fileIndexRoot, filename);
//		if (!file) {
//			cout << "No such file exists" << endl;
//			return;
//		}
//
//		FileVersion* version = file->versionRoot->versionChecker(file->versionRoot, versionNo);
//		if (!version) {
//			cout << "No such version exists" << endl;
//			return;
//		}
//
//		ofstream myfile;
//		myfile.open(outFileName);
//		if (myfile.is_open()) {
//			myfile << version->filename << '\n';
//			myfile << version->content << '\n';
//			myfile << version->size << '\n';
//			myfile << version->timestamp;
//			myfile.close();
//		}
//		else {
//			cout << "Error opening the file" << endl;
//			return;
//		}
//	}
//
//	string* searchFiles(string pattern) {
//		if (!fileIndexRoot)
//			return nullptr;
//
//		int totalFile = 0;
//		int x = 0;
//		int y = 0;
//		string s;
//		fileIndexRoot->countFiles(fileIndexRoot, totalFile, x, y, s);
//		string* str = new string[totalFile]();
//		int index = 0;
//		fileIndexRoot->searchPatten(fileIndexRoot, str, index, pattern);
//
//		return str;
//	}
//
//	/*SearchResultNode* searchContent(string keyword) {
//		if (!fileIndexRoot)
//			return nullptr;
//
//		int totalFile = 0;
//		int totalVersion = 0;
//		int y = 0;
//		string s;
//		fileIndexRoot->countFiles(fileIndexRoot, totalFile, y,totalVersion, s );
//		SearchResultNode* arr = new SearchResultNode[totalFile * totalVersion]();
//		int index = 0;
//		fileIndexRoot->searchKeyword(fileIndexRoot, arr, index, keyword);
//
//		return arr;
//	}*/
//
//	SearchResultNode* searchContent(string keyword) {
//		if (!fileIndexRoot)
//			return nullptr;
//
//		int totalFile = 0;
//		int totalVersion = 0;
//		int totalSize = 0;
//		string largest;
//
//		// Get total versions across all files
//		fileIndexRoot->countFiles(fileIndexRoot, totalFile, totalSize, totalVersion, largest);
//
//		// Allocate array for total versions (not totalFile * totalVersion)
//		SearchResultNode* arr = new SearchResultNode[totalVersion]();
//		int index = 0;
//
//		fileIndexRoot->searchKeyword(fileIndexRoot, arr, index, keyword);
//
//		return arr;
//	}
//
//	//FileVersion* getVersion(string filename, long timestamp) {
//	//	/*if (!fileIndexRoot)
//	//		return nullptr;
//
//	//	FileMetadata* meta = findFile(filename);
//	//	if (!meta) {
//	//		cout << "No such file exists" << endl;
//	//		return nullptr;
//	//	}
//	//	else {
//	//		int diff = abs(meta->versionRoot->timestamp - timestamp);
//	//		return meta->versionRoot->findVersion_closest(meta->versionRoot, timestamp, diff);
//	//	}*/
//
//	//	if (!fileIndexRoot)
//	//		return nullptr;
//
//	//	FileMetadata* meta = findFile(filename);
//	//	if (!meta) {
//	//		cout << "No such file exists" << endl;
//	//		return nullptr;
//	//	}
//
//	//	int diff = INT_MAX;  // <-- IMPORTANT: allow any version to be closer
//	//	return meta->versionRoot->findVersion_closest(meta->versionRoot, timestamp, diff);
//	//}
//
//	FileVersion* getVersion(string filename, long timestamp) {
//		if (!fileIndexRoot)
//			return nullptr;
//
//		FileMetadata* meta = findFile(filename);
//		if (!meta) {
//			cout << "No such file exists" << endl;
//			return nullptr;
//		}
//
//		// First try to find exact match
//		FileVersion* exactMatch = meta->versionRoot->findVersion_exact(meta->versionRoot, timestamp);
//
//		if (exactMatch) {
//			return exactMatch;  // Return exact match if found
//		}
//
//		// If no exact match, find closest
//		int diff = INT_MAX;
//		return meta->versionRoot->findVersion_closest(meta->versionRoot, timestamp, diff);
//	}
//
//
//	FileMetadata* findFile(string filename) {
//		if (!fileIndexRoot)
//			return nullptr;
//
//		return fileIndexRoot->search(fileIndexRoot, filename);
//	}
//
//	void listSnapshots() {
//		if (!snapshots) {
//			cout << "No snapshots" << endl;
//			return;
//		}
//
//		Snapshot* ptr = snapshots;
//		while (ptr) {
//			cout << ptr->name << endl;
//			ptr = ptr->next;
//		}
//		return;
//	}
//
//	long getLatestTimestamp(const string& filename) {
//		FileMetadata* meta = findFile(filename);
//		if (!meta || !meta->currentVersion)
//			return -1;
//		return meta->currentVersion->timestamp;
//	}
//
//
//	// Deletes ALL versions of a file from the AVL tree
//	void deleteAllVersions(FileVersion*& root) {
//		if (!root)
//			return;
//
//		// recursively delete left + right subtree first
//		deleteAllVersions(root->left);
//		deleteAllVersions(root->right);
//
//		// delete the root itself
//		delete root;
//		root = nullptr;
//	}
//
//	// Finds the leftmost node in the right subtree (in-order successor)
//	FileMetadata* leftmostInRightSubtree(FileMetadata* root) {
//		if (!root)
//			return nullptr;
//
//		while (root->left) {
//			root = root->left;
//		}
//
//		return root;
//	}
//
//	// Deleting the file from metadata BST
//	FileMetadata* deleteFileinMeta(FileMetadata*& root, string filename) {
//		if (!root)
//			return nullptr;
//
//		if (filename < root->filename) {
//			root->left = deleteFileinMeta(root->left, filename);
//		}
//		else if (filename > root->filename) {
//			root->right = deleteFileinMeta(root->right, filename);
//		}
//		else {
//			// Deleting all the versions of this file first
//			deleteAllVersions(root->versionRoot);
//
//			// Case 1: Leaf node
//			if (!root->left && !root->right) {
//				delete root;
//				return nullptr;
//			}
//
//			// Case 2: One child
//			if (!root->left) {
//				FileMetadata* child = root->right;
//				delete root;
//				return child;
//			}
//			else if (!root->right) {
//				FileMetadata* child = root->left;
//				delete root;
//				return child;
//			}
//
//			// Case 3: Two children
//			// Find the leftmost node in the right subtree
//			FileMetadata* successor = leftmostInRightSubtree(root->right);
//
//			// Swap metadata (including version roots)
//			swap(root->count, successor->count);
//			swap(root->currentVersion, successor->currentVersion);
//			swap(root->filename, successor->filename);
//			swap(root->lastModified, successor->lastModified);
//			swap(root->totalSize, successor->totalSize);
//			swap(root->totalVersions, successor->totalVersions);
//			swap(root->versionRoot, successor->versionRoot);
//
//			// Recursively delete the successor
//			root->right = deleteFileinMeta(root->right, successor->filename);
//		}
//
//		return root;
//	}
//
//
//	void deleteFile(string filename) {
//		// if the system is empty
//		if (!fileIndexRoot) {
//			cout << "No file in the system" << endl;
//			return;
//		}
//
//		// Checking if the file even exists or not
//		if (!findFile(filename)) {
//			cout << "No file with such name exists" << endl;
//			return;
//		}
//
//		// Proceeding to delete the file from the BST and all its versions
//		fileIndexRoot = deleteFileinMeta(fileIndexRoot, filename);
//		cout << "File \"" << filename << "\" and all its versions have been deleted." << endl;
//	}
//
//
//	// Saving to disk
//	void saveFileHelper_version(FileVersion* root, ofstream& myfile) {
//		if (!root)
//			return;
//
//		saveFileHelper_version(root->left, myfile);
//		// Writing to file the meta data
//		myfile << "~Name^" << root->filename << '\n';
//		myfile << "~Content^" << root->content << "\n";
//		saveFileHelper_version(root->right, myfile);
//	}
//
//	void saveFileHelper_meta(FileMetadata* root, ofstream& myfile) {
//		if (!root) {
//			return;
//		}
//		saveFileHelper_meta(root->left, myfile);
//
//		// Writing to file
//		saveFileHelper_version(root->versionRoot, myfile);
//
//		saveFileHelper_meta(root->right, myfile);
//
//	}
//
//	// Saving data to the file
//	void saveToDisk(string outfile) {
//		// IF the system is empty
//		if (!fileIndexRoot) {
//			cout << "No file in the system" << endl;
//			return;
//		}
//
//		ofstream myfile;
//		myfile.open(outfile);
//		if (!myfile.is_open()) {
//			cout << "Error in opening the file" << endl;
//			return;
//		}
//
//		saveFileHelper_meta(fileIndexRoot, myfile);
//
//		myfile.close();
//
//	}
//
//
//	// Loading data from the file
//
//	//void loadFromFile(string filename) {
//
//	//	ifstream myfile(filename);
//	//	if (!myfile.is_open()) {
//	//		cout << "Couldn't open the file" << endl;
//	//		return;
//	//	}
//
//	//	char ch;
//	//	while (myfile.get(ch)) {
//	//		
//	//		string data;
//
//	//		if (ch == '(') {
//	//			while (myfile.get(ch) && ch != ')') {
//	//				data += ch;
//	//			}
//	//		}
//
//	//		string name;
//	//		string content;
//	//		if (data == "Name") {
//	//			// Extracting the name
//	//			while (myfile.get(ch) && ch != '(') {
//	//				name += ch;
//	//			}
//	//		}
//	//		else if (data == "Content") {
//	//			while (myfile.get(ch) && ch != '(') {
//	//				content += ch;
//	//			}
//	//		}
//	//		if(!name.empty())
//	//			cout << "Name : " << name << endl;
//	//		if(!content.empty())
//	//		cout << "Content : " << content << endl;
//
//	//		
//
//	//	}
//	//	myfile.close();
//	//}
//
//	void loadFromFile(string filename) {
//		ifstream myfile(filename);
//		if (!myfile.is_open()) {
//			cout << "Couldn't open the file" << endl;
//			return;
//		}
//
//		char ch;
//		while (myfile.get(ch)) {
//			string data;
//
//			if (ch == '~') { // Using ~ as opening delimiter
//				while (myfile.get(ch) && ch != '^') { // Using ^ as closing delimiter
//					data += ch;
//				}
//			}
//
//			string name;
//			string content;
//			if (data == "Name") {
//				// Extracting the name until next ~
//				while (myfile.get(ch) && ch != '~') {
//					name += ch;
//				}
//				// Put back the ~ so it can be detected in next iteration
//				if (ch == '~') {
//					myfile.putback(ch);
//				}
//			}
//			else if (data == "Content") {
//				// Extracting the content until next ~
//				while (myfile.get(ch) && ch != '~') {
//					content += ch;
//				}
//				// Put back the ~ so it can be detected in next iteration
//				if (ch == '~') {
//					myfile.putback(ch);
//				}
//			}
//
//			/*if (!name.empty())
//				cout << "Name : " << name << endl;
//			if (!content.empty())
//				cout << "Content : " << content << endl;*/
//
//			createFile(name, content);
//
//		}
//		myfile.close();
//	}
//};

//
//
//#pragma once
//#include <iostream>
//#include <ctime>
//#include <fstream>
//using namespace std;
//
//// Forward declarations
//class FileMetadata;
//class FileVersion;
//class Snapshot;
//
//// comparison of string
//string toLowerCase(string str) {
//	for (int i = 0; str[i] != 0; i++) {
//		if (str[i] >= 'A' && str[i] <= 'Z') {
//			str[i] += 32;
//		}
//	}
//	return str;
//}
//
//bool compare(string str1, string str2) {
//	string newStr1 = toLowerCase(str1);
//	string newStr2 = toLowerCase(str2);
//
//	for (int i = 0; newStr1[i] != 0; i++) {
//		if (newStr1[i] == newStr2[0]) {
//			bool match = true;
//			for (int j = 0; newStr2[j] != 0; j++) {
//				if (newStr1[i + j] == 0) {
//					match = false;
//					break;
//				}
//				if (newStr1[j + i] != newStr2[j]) {
//					match = false;
//					break;
//				}
//			}
//			if (match)
//				return true;
//		}
//	}
//	return false;
//}
//
//// -------------- SearchResultNode ----------
//struct SearchResultNode {
//	string filename;
//	int versionNumber;
//
//	SearchResultNode() {
//		versionNumber = 0;
//		filename = "";
//	}
//};
//
//// ---------------- FileVersion (AVL key: timestamp) ----------------
//class FileVersion {
//private:
//	int getHeight(FileVersion* root) {
//		if (!root) return 0;
//		return root->height;
//	}
//
//	FileVersion* rightRotation(FileVersion* root) {
//		FileVersion* child = root->left;
//		FileVersion* childright = child->right;
//		child->right = root;
//		root->left = childright;
//
//		root->height = 1 + max(getHeight(root->left), getHeight(root->right));
//		child->height = 1 + max(getHeight(child->left), getHeight(child->right));
//
//		return child;
//	}
//
//	FileVersion* leftRotation(FileVersion* root) {
//		FileVersion* child = root->right;
//		FileVersion* childleft = child->left;
//		child->left = root;
//		root->right = childleft;
//
//		root->height = 1 + max(getHeight(root->left), getHeight(root->right));
//		child->height = 1 + max(getHeight(child->left), getHeight(child->right));
//
//		return child;
//	}
//
//public:
//	string filename;
//	string content;
//	int size;
//	long timestamp;
//	int versionNumber;
//	FileVersion* left;
//	FileVersion* right;
//	int height;
//
//	// Default Constructor
//	FileVersion() {
//		size = 0;
//		timestamp = 0;
//		versionNumber = 0;
//		height = 0;
//		left = right = nullptr;
//	}
//
//	// Constructor with FileMetadata - DECLARATION ONLY
//	FileVersion(FileMetadata*& file, string content);
//
//	FileVersion* versionChecker(FileVersion* root, int versionNo) {
//		if (!root) return nullptr;
//
//		if (root->versionNumber == versionNo)
//			return root;
//
//		FileVersion* left = versionChecker(root->left, versionNo);
//		if (left) return left;
//
//		return versionChecker(root->right, versionNo);
//	}
//
//	void versionPrinting(FileVersion* root) {
//		if (!root)
//			return;
//
//		versionPrinting(root->left);
//		cout << root->versionNumber << " " << root->timestamp << " " << root->size << endl;
//		versionPrinting(root->right);
//	}
//
//	void analyzer(FileVersion* root, int& sizeDiff) {
//		if (!root)
//			return;
//
//		cout << "Version " << root->versionNumber
//			<< " | Size: " << root->size
//			<< " | Diff: " << abs(sizeDiff - root->size)
//			<< " | " << root->timestamp
//			<< endl;
//		sizeDiff = root->size;
//
//		analyzer(root->right, sizeDiff);
//	}
//
//	// Add this new function to find exact timestamp match
//	FileVersion* findVersion_exact(FileVersion* root, long timestamp) {
//		if (!root)
//			return nullptr;
//
//		if (timestamp < root->timestamp)
//			return findVersion_exact(root->left, timestamp);
//		else if (timestamp > root->timestamp)
//			return findVersion_exact(root->right, timestamp);
//		else
//			return root;  // Exact match found
//	}
//
//	// Keep this for fallback when exact match not found
//	FileVersion* findVersion_closest(FileVersion* root, long timestamp, int& diff, FileVersion* current = nullptr) {
//		if (!root)
//			return current;
//
//		int currentDiff = abs(root->timestamp - timestamp);
//
//		if (currentDiff < diff) {
//			diff = currentDiff;
//			current = root;
//		}
//
//		// Traverse both subtrees
//		current = findVersion_closest(root->left, timestamp, diff, current);
//		current = findVersion_closest(root->right, timestamp, diff, current);
//
//		return current;
//	}
//
//	void keywordChecker(FileVersion* root, SearchResultNode* arr, int& index, string keyword) {
//		if (!root)
//			return;
//
//		if (compare(root->content, keyword)) {
//			arr[index].filename = root->filename;
//			arr[index].versionNumber = root->versionNumber;
//			index++;
//		}
//
//		keywordChecker(root->left, arr, index, keyword);
//		keywordChecker(root->right, arr, index, keyword);
//	}
//
//	void insertVersion(FileVersion*& root, FileVersion* version) {
//		if (!root) {
//			root = version;
//			return;
//		}
//
//		if (version->timestamp < root->timestamp) {
//			insertVersion(root->left, version);
//		}
//		else if (version->timestamp > root->timestamp) {
//			insertVersion(root->right, version);
//		}
//		else {
//			return;
//		}
//
//		root->height = 1 + max(getHeight(root->left), getHeight(root->right));
//		int balanceFactor = getHeight(root->left) - getHeight(root->right);
//
//		if (balanceFactor > 1) {
//			if (root->left->timestamp > version->timestamp) {
//				root = rightRotation(root);
//			}
//			else if (root->left->timestamp < version->timestamp) {
//				root->left = leftRotation(root->left);
//				root = rightRotation(root);
//			}
//		}
//		else if (balanceFactor < -1) {
//			if (root->right->timestamp > version->timestamp) {
//				root->right = rightRotation(root->right);
//				root = leftRotation(root);
//			}
//			else if (root->right->timestamp < version->timestamp) {
//				root = leftRotation(root);
//			}
//		}
//	}
//
//
//};
//
//// ---------------- FileMetadata (BST key: filename) ----------------
//class FileMetadata {
//public:
//	int count;
//	string filename;
//	FileVersion* currentVersion;
//	FileVersion* versionRoot;
//	int totalVersions;
//	long lastModified;
//	int totalSize;
//	FileMetadata* left;
//	FileMetadata* right;
//	int height;
//
//	FileMetadata() {
//		count = 0;
//		currentVersion = versionRoot = nullptr;
//		totalVersions = 0;
//		totalSize = 0;
//		lastModified = 0;
//		left = right = nullptr;
//		height = 0;
//	}
//
//	FileMetadata(string file) {
//		filename = file;
//		currentVersion = versionRoot = nullptr;
//		totalSize = totalVersions = lastModified = 0;
//		left = right = nullptr;
//		count = 0;
//		height = 1;
//	}
//
//	int getHeight_meta(FileMetadata* root) {
//		if (!root)
//			return 0;
//
//		else return root->height;
//	}
//
//	void countFiles(FileMetadata* root, int& totalFile, int& totalSize, int& totalVersion, string& largest, int largestSize = 0) {
//		if (!root)
//			return;
//
//		totalFile++;
//		totalSize += root->totalSize;
//		totalVersion += root->totalVersions;
//
//		// Update largest if current file is bigger
//		if (root->totalSize > largestSize) {
//			largest = root->filename;
//			largestSize = root->totalSize;
//		}
//
//		// Pass the current largestSize to both children
//		countFiles(root->left, totalFile, totalSize, totalVersion, largest, largestSize);
//		countFiles(root->right, totalFile, totalSize, totalVersion, largest, largestSize);
//	}
//
//	FileMetadata* search(FileMetadata* root, string filename) {
//		if (!root)
//			return nullptr;
//
//		if (filename < root->filename) return search(root->left, filename);
//		else if (filename > root->filename) return search(root->right, filename);
//		else {
//			return root;
//		}
//	}
//
//	void insertMetaFile(FileMetadata*& root, FileMetadata* file, string content) {
//		if (!root) {
//			root = file;
//			root->count++;
//			FileVersion* version = new FileVersion(file, content);
//			file->currentVersion = version;
//
//			if (!root->versionRoot) {
//				root->versionRoot = version;
//				return;
//			}
//			else {
//				root->versionRoot->insertVersion(root->versionRoot, version);
//			}
//		}
//
//		if (file->filename > root->filename) {
//			insertMetaFile(root->right, file, content);
//		}
//		else if (file->filename < root->filename) {
//			insertMetaFile(root->left, file, content);
//		}
//		else {
//			commitChange(root, file->filename, content);
//			return;
//		}
//
//
//		// Adjusting height
//		root->height = 1 + max(getHeight_meta(root->left), getHeight_meta(root->right));
//	}
//
//	void commitChange(FileMetadata*& root, string fileName, string content) {
//		if (!root)
//			return;
//
//		if (fileName < root->filename) {
//			commitChange(root->left, fileName, content);
//		}
//		else if (fileName > root->filename) {
//			commitChange(root->right, fileName, content);
//		}
//		else {
//			// We found the file node
//			FileVersion* version = new FileVersion(root, content);
//			root->currentVersion = version;
//
//			// Store version in this file's version tree, not the global root
//			if (!root->versionRoot) {
//				root->versionRoot = version;
//			}
//			else {
//				root->versionRoot->insertVersion(root->versionRoot, version);
//			}
//
//			return;
//		}
//
//		// Update height after recursive call returns
//		root->height = 1 + max(getHeight_meta(root->left), getHeight_meta(root->right));
//	}
//
//	void searchPatten(FileMetadata* root, string*& strArr, int& index, string pattern) {
//		if (!root)
//			return;
//
//		if (compare(root->filename, pattern)) {
//			strArr[index++] = root->filename;
//		}
//
//		searchPatten(root->left, strArr, index, pattern);
//		searchPatten(root->right, strArr, index, pattern);
//	}
//
//	void searchKeyword(FileMetadata* root, SearchResultNode* arr, int& index, string keyword) {
//		if (!root)
//			return;
//
//		// Search in left subtree first
//		searchKeyword(root->left, arr, index, keyword);
//
//		// Check versions in current file
//		root->versionRoot->keywordChecker(root->versionRoot, arr, index, keyword);
//
//		// Search in right subtree
//		searchKeyword(root->right, arr, index, keyword);
//	}
//
//
//};
//
//// NOW define the FileVersion constructor that uses FileMetadata
//inline FileVersion::FileVersion(FileMetadata*& file, string content) {
//	this->filename = file->filename;
//	this->content = content;
//	this->size = int(content.size());
//	this->timestamp = static_cast<long>(time(nullptr));
//	this->versionNumber = file->totalVersions + 1;
//	this->height = 1;
//	left = right = nullptr;
//
//	file->lastModified = static_cast<long>(time(nullptr));
//	file->totalSize += this->size;
//	file->totalVersions++;
//}
//
//// ---------------- Snapshot ----------------
//class Snapshot {
//private:
//	FileVersion* versionCopy(FileVersion* root) {
//		if (!root)
//			return nullptr;
//
//		FileVersion* temp = new FileVersion();
//		temp->filename = root->filename;
//		temp->height = root->height;
//		temp->size = root->size;
//		temp->timestamp = root->timestamp;
//		temp->versionNumber = root->versionNumber;
//		temp->content = root->content;
//
//		temp->left = versionCopy(root->left);
//		temp->right = versionCopy(root->right);
//
//		return temp;
//	}
//
//	FileVersion* findVersion(FileVersion* root, long timeStamp) {
//		if (!root)
//			return nullptr;
//
//		if (timeStamp < root->timestamp) return findVersion(root->left, timeStamp);
//		else if (timeStamp > root->timestamp) return findVersion(root->right, timeStamp);
//		else
//			return root;
//	}
//
//	FileMetadata* copyTree(FileMetadata* root) {
//		if (!root)
//			return nullptr;
//
//		FileMetadata* temp = new FileMetadata(root->filename);
//		temp->count = root->count;
//		temp->lastModified = root->lastModified;
//		temp->totalSize = root->totalSize;
//		temp->totalVersions = root->totalVersions;
//		temp->height = root->height;
//		temp->versionRoot = versionCopy(root->versionRoot);
//		temp->currentVersion = findVersion(temp->versionRoot, root->currentVersion->timestamp);
//
//		temp->left = copyTree(root->left);
//		temp->right = copyTree(root->right);
//
//		return temp;
//	}
//
//public:
//	string name;
//	FileMetadata* metaRootCopy;
//	Snapshot* next;
//
//	Snapshot(string name, FileMetadata* root) {
//		this->name = name;
//		this->metaRootCopy = copyTree(root);
//		next = nullptr;
//	}
//
//	Snapshot* finder(Snapshot* root, string name) {
//		if (!root)
//			return nullptr;
//
//		Snapshot* ptr = root;
//		while (ptr && ptr->name != name) {
//			ptr = ptr->next;
//		}
//		return ptr;
//	}
//};
//
//// ---------------- VersionedFileSystem ----------------
//class VersionedFileSystem {
//public:
//	FileMetadata* fileIndexRoot;
//	Snapshot* snapshots;
//
//	VersionedFileSystem() {
//		fileIndexRoot = nullptr;
//		snapshots = nullptr;
//	}
//
//	void createFile(string filename, string content) {
//		FileMetadata* file = new FileMetadata(filename);
//
//		if (!fileIndexRoot) {
//			fileIndexRoot = file;
//			FileVersion* version = new FileVersion(fileIndexRoot, content);
//			file->currentVersion = version;
//			file->versionRoot = version;
//		}
//		else {
//			fileIndexRoot->insertMetaFile(fileIndexRoot, file, content);
//		}
//	}
//
//	void commitVersion(string filename, string newContent) {
//		if (!fileIndexRoot) {
//			cout << "Such file doesn't exist" << endl;
//			return;
//		}
//
//		FileMetadata* found = fileIndexRoot->search(fileIndexRoot, filename);
//		if (!found) {
//			cout << "Such file doesn't exist" << endl;
//			return;
//		}
//
//		fileIndexRoot->commitChange(fileIndexRoot, filename, newContent);
//	}
//
//	void analyzeFileHistory(string filename) {
//		if (!fileIndexRoot) {
//			cout << "System contains no file" << endl;
//			return;
//		}
//
//		FileMetadata* file = findFile(filename);
//		if (!file) {
//			cout << "No file of such name exists." << endl;
//			return;
//		}
//		else {
//			cout << file->totalVersions << endl;
//			cout << file->totalSize << endl;
//
//			int sizeDiff = 0;
//			file->versionRoot->analyzer(file->versionRoot, sizeDiff);
//		}
//	}
//
//	void storageAnalysis() {
//		if (!fileIndexRoot) {
//			cout << "System is empty" << endl;
//			return;
//		}
//
//		int totalFiles = 0;
//		int totalVersion = 0;
//		int totalSize = 0;
//		string largestFile = fileIndexRoot->filename;
//
//		fileIndexRoot->countFiles(fileIndexRoot, totalFiles, totalSize, totalVersion, largestFile, fileIndexRoot->totalSize);
//
//		cout << "Total Files in the system : " << totalFiles << endl;
//		cout << "Total Versions in the system : " << totalVersion << endl;
//		cout << "Total size of the system : " << totalSize << endl;
//		cout << "Largest file in the system : " << largestFile << endl;
//		cout << "Height of the BST : " << fileIndexRoot->height << endl;
//	}
//
//	void createSnapshot(string snapshotName) {
//		if (!fileIndexRoot)
//			return;
//
//		if (!snapshots) {
//			snapshots = new Snapshot(snapshotName, fileIndexRoot);
//			return;
//		}
//
//		Snapshot* newSnap = new Snapshot(snapshotName, fileIndexRoot);
//		newSnap->next = snapshots;
//		snapshots = newSnap;
//	}
//
//	void restoreSnapshot(string snapshotName) {
//		if (!snapshots) {
//			cout << "No snapshots exist" << endl;
//			return;
//		}
//
//		Snapshot* toret = snapshots->finder(snapshots, snapshotName);
//		if (!toret) {
//			cout << "No snapshot with this name found." << endl;
//			return;
//		}
//
//		fileIndexRoot = toret->metaRootCopy;
//		return;
//	}
//
//	void printFileVersions(string filename) {
//		if (!fileIndexRoot) {
//			cout << "System is empty" << endl;
//			return;
//		}
//
//		FileMetadata* version = fileIndexRoot->search(fileIndexRoot, filename);
//		if (!version) {
//			cout << "No such file exists" << endl;
//			return;
//		}
//
//		version->versionRoot->versionPrinting(version->versionRoot);
//	}
//
//	void exportFile(string filename, int versionNo, const string& outFileName) {
//		if (!fileIndexRoot) {
//			cout << "The system is empty" << endl;
//			return;
//		}
//		FileMetadata* file = fileIndexRoot->search(fileIndexRoot, filename);
//		if (!file) {
//			cout << "No such file exists" << endl;
//			return;
//		}
//
//		FileVersion* version = file->versionRoot->versionChecker(file->versionRoot, versionNo);
//		if (!version) {
//			cout << "No such version exists" << endl;
//			return;
//		}
//
//		ofstream myfile;
//		myfile.open(outFileName);
//		if (myfile.is_open()) {
//			// Write only the content (test expects this)
//			myfile << version->content;
//			myfile.close();
//		}
//		else {
//			cout << "Error opening the file" << endl;
//			return;
//		}
//	}
//
//	string* searchFiles(string pattern) {
//		if (!fileIndexRoot)
//			return nullptr;
//
//		int totalFile = 0;
//		int x = 0;
//		int y = 0;
//		string s;
//		fileIndexRoot->countFiles(fileIndexRoot, totalFile, x, y, s);
//
//		// If no files, return nullptr
//		if (totalFile == 0)
//			return nullptr;
//
//		string* str = new string[totalFile]();
//		int index = 0;
//		fileIndexRoot->searchPatten(fileIndexRoot, str, index, pattern);
//
//		// If no matches found, return nullptr
//		if (index == 0)
//			return nullptr;
//
//		return str;
//	}
//
//	SearchResultNode* searchContent(string keyword) {
//		if (!fileIndexRoot)
//			return nullptr;
//
//		int totalFile = 0;
//		int totalVersion = 0;
//		int totalSize = 0;
//		string largest;
//
//		// Get total versions across all files
//		fileIndexRoot->countFiles(fileIndexRoot, totalFile, totalSize, totalVersion, largest);
//
//		// Allocate array for total versions (not totalFile * totalVersion)
//		SearchResultNode* arr = new SearchResultNode[totalVersion]();
//		int index = 0;
//
//		fileIndexRoot->searchKeyword(fileIndexRoot, arr, index, keyword);
//
//		return arr;
//	}
//
//	FileVersion* getVersion(string filename, long timestamp) {
//		if (!fileIndexRoot)
//			return nullptr;
//
//		FileMetadata* meta = findFile(filename);
//		if (!meta) {
//			cout << "No such file exists" << endl;
//			return nullptr;
//		}
//
//		// First try to find exact match
//		FileVersion* exactMatch = meta->versionRoot->findVersion_exact(meta->versionRoot, timestamp);
//
//		if (exactMatch) {
//			return exactMatch;  // Return exact match if found
//		}
//
//		// If no exact match, find closest
//		int diff = INT_MAX;
//		return meta->versionRoot->findVersion_closest(meta->versionRoot, timestamp, diff);
//	}
//
//
//	FileMetadata* findFile(string filename) {
//		if (!fileIndexRoot)
//			return nullptr;
//
//		return fileIndexRoot->search(fileIndexRoot, filename);
//	}
//
//	void listSnapshots() {
//		if (!snapshots) {
//			cout << "No snapshots" << endl;
//			return;
//		}
//
//		Snapshot* ptr = snapshots;
//		while (ptr) {
//			cout << ptr->name << endl;
//			ptr = ptr->next;
//		}
//		return;
//	}
//
//	long getLatestTimestamp(const string& filename) {
//		FileMetadata* meta = findFile(filename);
//		if (!meta || !meta->currentVersion)
//			return -1;
//		return meta->currentVersion->timestamp;
//	}
//
//
//	// Deletes ALL versions of a file from the AVL tree
//	void deleteAllVersions(FileVersion*& root) {
//		if (!root)
//			return;
//
//		// recursively delete left + right subtree first
//		deleteAllVersions(root->left);
//		deleteAllVersions(root->right);
//
//		// delete the root itself
//		delete root;
//		root = nullptr;
//	}
//
//	// Finds the leftmost node in the right subtree (in-order successor)
//	FileMetadata* leftmostInRightSubtree(FileMetadata* root) {
//		if (!root)
//			return nullptr;
//
//		while (root->left) {
//			root = root->left;
//		}
//
//		return root;
//	}
//
//	// Deleting the file from metadata BST
//	FileMetadata* deleteFileinMeta(FileMetadata*& root, string filename) {
//		if (!root)
//			return nullptr;
//
//		if (filename < root->filename) {
//			root->left = deleteFileinMeta(root->left, filename);
//		}
//		else if (filename > root->filename) {
//			root->right = deleteFileinMeta(root->right, filename);
//		}
//		else {
//			// Deleting all the versions of this file first
//			deleteAllVersions(root->versionRoot);
//
//			// Case 1: Leaf node
//			if (!root->left && !root->right) {
//				delete root;
//				return nullptr;
//			}
//
//			// Case 2: One child
//			if (!root->left) {
//				FileMetadata* child = root->right;
//				delete root;
//				return child;
//			}
//			else if (!root->right) {
//				FileMetadata* child = root->left;
//				delete root;
//				return child;
//			}
//
//			// Case 3: Two children
//			// Find the leftmost node in the right subtree
//			FileMetadata* successor = leftmostInRightSubtree(root->right);
//
//			// Swap metadata (including version roots)
//			swap(root->count, successor->count);
//			swap(root->currentVersion, successor->currentVersion);
//			swap(root->filename, successor->filename);
//			swap(root->lastModified, successor->lastModified);
//			swap(root->totalSize, successor->totalSize);
//			swap(root->totalVersions, successor->totalVersions);
//			swap(root->versionRoot, successor->versionRoot);
//
//			// Recursively delete the successor
//			root->right = deleteFileinMeta(root->right, successor->filename);
//		}
//
//		return root;
//	}
//
//
//	void deleteFile(string filename) {
//		// if the system is empty
//		if (!fileIndexRoot) {
//			cout << "No file in the system" << endl;
//			return;
//		}
//
//		// Checking if the file even exists or not
//		if (!findFile(filename)) {
//			cout << "No file with such name exists" << endl;
//			return;
//		}
//
//		// Proceeding to delete the file from the BST and all its versions
//		fileIndexRoot = deleteFileinMeta(fileIndexRoot, filename);
//		// Removed cout to make deletion silent for tests
//	}
//
//
//	// Saving to disk
//	void saveFileHelper_version(FileVersion* root, ofstream& myfile) {
//		if (!root)
//			return;
//
//		saveFileHelper_version(root->left, myfile);
//		// Writing to file the meta data
//		myfile << "~Name^" << root->filename << '\n';
//		myfile << "~Content^" << root->content << "\n";
//		saveFileHelper_version(root->right, myfile);
//	}
//
//	void saveFileHelper_meta(FileMetadata* root, ofstream& myfile) {
//		if (!root) {
//			return;
//		}
//		saveFileHelper_meta(root->left, myfile);
//
//		// Writing to file
//		saveFileHelper_version(root->versionRoot, myfile);
//
//		saveFileHelper_meta(root->right, myfile);
//
//	}
//
//	// Saving data to the file
//	void saveToDisk(string outfile) {
//		// IF the system is empty
//		if (!fileIndexRoot) {
//			cout << "No file in the system" << endl;
//			return;
//		}
//
//		ofstream myfile;
//		myfile.open(outfile);
//		if (!myfile.is_open()) {
//			cout << "Error in opening the file" << endl;
//			return;
//		}
//
//		saveFileHelper_meta(fileIndexRoot, myfile);
//
//		myfile.close();
//
//	}
//
//
//	// Loading data from the file
//	void loadFromFile(string filename) {
//		ifstream myfile(filename);
//		if (!myfile.is_open()) {
//			cout << "Couldn't open the file" << endl;
//			return;
//		}
//
//		string name = "";
//		string content = "";
//		char ch;
//
//		while (myfile.get(ch)) {
//			string data;
//
//			if (ch == '~') {
//				while (myfile.get(ch) && ch != '^') {
//					data += ch;
//				}
//			}
//
//			if (data == "Name") {
//				name = "";
//				// Extracting the name until next ~
//				while (myfile.get(ch) && ch != '~') {
//					if (ch != '\n' && ch != '\r')  // Skip newlines
//						name += ch;
//				}
//				if (ch == '~') {
//					myfile.putback(ch);
//				}
//			}
//			else if (data == "Content") {
//				content = "";
//				// Extracting the content until next ~
//				while (myfile.get(ch) && ch != '~') {
//					if (ch != '\n' && ch != '\r')  // Skip newlines
//						content += ch;
//				}
//				if (ch == '~') {
//					myfile.putback(ch);
//				}
//
//				// Create file only when both name and content are ready
//				if (!name.empty() && !content.empty()) {
//					createFile(name, content);
//					name = "";
//					content = "";
//				}
//			}
//		}
//		myfile.close();
//	}
//};



#pragma once
#include <iostream>
#include <ctime>
#include <fstream>
using namespace std;

// Forward declarations
class FileMetadata;
class FileVersion;
class Snapshot;

// comparison of string
string toLowerCase(string str) {
	for (int i = 0; str[i] != 0; i++) {
		if (str[i] >= 'A' && str[i] <= 'Z') {
			str[i] += 32;
		}
	}
	return str;
}

bool compare(string str1, string str2) {
	string newStr1 = toLowerCase(str1);
	string newStr2 = toLowerCase(str2);

	for (int i = 0; newStr1[i] != 0; i++) {
		if (newStr1[i] == newStr2[0]) {
			bool match = true;
			for (int j = 0; newStr2[j] != 0; j++) {
				if (newStr1[i + j] == 0) {
					match = false;
					break;
				}
				if (newStr1[j + i] != newStr2[j]) {
					match = false;
					break;
				}
			}
			if (match)
				return true;
		}
	}
	return false;
}

// -------------- SearchResultNode ----------
struct SearchResultNode {
	string filename;
	int versionNumber;

	SearchResultNode() {
		versionNumber = 0;
		filename = "";
	}
};

// ---------------- FileVersion (AVL key: timestamp) ----------------
class FileVersion {
private:
	int getHeight(FileVersion* root) {
		if (!root) return 0;
		return root->height;
	}

	FileVersion* rightRotation(FileVersion* root) {
		FileVersion* child = root->left;
		FileVersion* childright = child->right;
		child->right = root;
		root->left = childright;

		root->height = 1 + max(getHeight(root->left), getHeight(root->right));
		child->height = 1 + max(getHeight(child->left), getHeight(child->right));

		return child;
	}

	FileVersion* leftRotation(FileVersion* root) {
		FileVersion* child = root->right;
		FileVersion* childleft = child->left;
		child->left = root;
		root->right = childleft;

		root->height = 1 + max(getHeight(root->left), getHeight(root->right));
		child->height = 1 + max(getHeight(child->left), getHeight(child->right));

		return child;
	}

public:
	string filename;
	string content;
	int size;
	long timestamp;
	int versionNumber;
	FileVersion* left;
	FileVersion* right;
	int height;

	// Default Constructor
	FileVersion() {
		size = 0;
		timestamp = 0;
		versionNumber = 0;
		height = 1;
		left = right = nullptr;
	}

	// Constructor with FileMetadata - DECLARATION ONLY
	FileVersion(FileMetadata*& file, string content);

	FileVersion* versionChecker(FileVersion* root, int versionNo) {
		if (!root) return nullptr;

		if (root->versionNumber == versionNo)
			return root;

		FileVersion* left = versionChecker(root->left, versionNo);
		if (left) return left;

		return versionChecker(root->right, versionNo);
	}

	void versionPrinting(FileVersion* root) {
		if (!root)
			return;

		versionPrinting(root->left);
		cout << root->versionNumber << " " << root->timestamp << " " << root->size << endl;
		versionPrinting(root->right);
	}

	/*void analyzer(FileVersion* root, int& sizeDiff, int& prevSize) {
		if (!root)
			return;

		analyzer(root->left, sizeDiff, prevSize);

		cout << "Version " << root->versionNumber
			<< " | Size: " << root->size
			<< " | Diff: " << abs(prevSize - root->size)
			<< " | " << root->timestamp
			<< endl;
		prevSize = root->size;

		analyzer(root->right, sizeDiff, prevSize);
	}*/


	void analyzer(FileVersion* root, int& prevSize) {
		if (!root)
			return;

		analyzer(root->left, prevSize);

		// Convert timestamp to readable format
		time_t rawtime = root->timestamp;
		struct tm* timeinfo = localtime(&rawtime);
		char buffer[80];
		strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);

		// Calculate difference
		int diff = root->size - prevSize;

		cout << "v" << root->versionNumber << " | " << buffer << " | Size: " << root->size << " bytes";

		if (prevSize != 0) {
			if (diff > 0) {
				cout << " (+" << diff << ")";
			}
			else if (diff < 0) {
				cout << " (" << diff << ")";
			}
		}
		cout << endl;

		prevSize = root->size;

		analyzer(root->right, prevSize);
	}
	
	// Add this new function to find exact timestamp match
	FileVersion* findVersion_exact(FileVersion* root, long timestamp) {
		if (!root)
			return nullptr;

		if (timestamp < root->timestamp)
			return findVersion_exact(root->left, timestamp);
		else if (timestamp > root->timestamp)
			return findVersion_exact(root->right, timestamp);
		else
			return root;  // Exact match found
	}

	// Keep this for fallback when exact match not found
	FileVersion* findVersion_closest(FileVersion* root, long timestamp, int& diff, FileVersion* current = nullptr) {
		if (!root)
			return current;

		int currentDiff = abs(root->timestamp - timestamp);

		if (currentDiff < diff) {
			diff = currentDiff;
			current = root;
		}

		// Traverse both subtrees
		current = findVersion_closest(root->left, timestamp, diff, current);
		current = findVersion_closest(root->right, timestamp, diff, current);

		return current;
	}

	void keywordChecker(FileVersion* root, SearchResultNode* arr, int& index, string keyword) {
		if (!root)
			return;

		if (compare(root->content, keyword)) {
			arr[index].filename = root->filename;
			arr[index].versionNumber = root->versionNumber;
			index++;
		}

		keywordChecker(root->left, arr, index, keyword);
		keywordChecker(root->right, arr, index, keyword);
	}

	void insertVersion(FileVersion*& root, FileVersion* version) {
		if (!root) {
			root = version;
			return;
		}

		if (version->timestamp < root->timestamp) {
			insertVersion(root->left, version);
		}
		else if (version->timestamp > root->timestamp) {
			insertVersion(root->right, version);
		}
		else {
			return;
		}

		root->height = 1 + max(getHeight(root->left), getHeight(root->right));
		int balanceFactor = getHeight(root->left) - getHeight(root->right);

		if (balanceFactor > 1) {
			if (root->left->timestamp > version->timestamp) {
				root = rightRotation(root);
			}
			else if (root->left->timestamp < version->timestamp) {
				root->left = leftRotation(root->left);
				root = rightRotation(root);
			}
		}
		else if (balanceFactor < -1) {
			if (root->right->timestamp > version->timestamp) {
				root->right = rightRotation(root->right);
				root = leftRotation(root);
			}
			else if (root->right->timestamp < version->timestamp) {
				root = leftRotation(root);
			}
		}
	}


};

// ---------------- FileMetadata (BST key: filename) ----------------
class FileMetadata {
public:
	int count;
	string filename;
	FileVersion* currentVersion;
	FileVersion* versionRoot;
	int totalVersions;
	long lastModified;
	int totalSize;
	FileMetadata* left;
	FileMetadata* right;
	int height;

	FileMetadata() {
		count = 0;
		currentVersion = versionRoot = nullptr;
		totalVersions = 0;
		totalSize = 0;
		lastModified = 0;
		left = right = nullptr;
		height = 1;
	}

	FileMetadata(string file) {
		filename = file;
		currentVersion = versionRoot = nullptr;
		totalSize = totalVersions = lastModified = 0;
		left = right = nullptr;
		count = 0;
		height = 1;
	}

	int getHeight_meta(FileMetadata* root) {
		if (!root)
			return 0;

		else return root->height;
	}

	void countFiles(FileMetadata* root, int& totalFile, int& totalSize, int& totalVersion, string& largest, int largestSize = 0) {
		if (!root)
			return;

		totalFile++;
		totalSize += root->totalSize;
		totalVersion += root->totalVersions;

		// Update largest if current file is bigger
		if (root->totalSize > largestSize) {
			largest = root->filename;
			largestSize = root->totalSize;
		}

		// Pass the current largestSize to both children
		countFiles(root->left, totalFile, totalSize, totalVersion, largest, largestSize);
		countFiles(root->right, totalFile, totalSize, totalVersion, largest, largestSize);
	}

	FileMetadata* search(FileMetadata* root, string filename) {
		if (!root)
			return nullptr;

		if (filename < root->filename) return search(root->left, filename);
		else if (filename > root->filename) return search(root->right, filename);
		else {
			return root;
		}
	}

	void insertMetaFile(FileMetadata*& root, FileMetadata* file, string content) {
		if (!root) {
			root = file;
			root->count++;
			FileVersion* version = new FileVersion(file, content);
			file->currentVersion = version;

			if (!root->versionRoot) {
				root->versionRoot = version;
				return;
			}
			else {
				root->versionRoot->insertVersion(root->versionRoot, version);
			}
		}

		if (file->filename > root->filename) {
			insertMetaFile(root->right, file, content);
		}
		else if (file->filename < root->filename) {
			insertMetaFile(root->left, file, content);
		}
		else {
			commitChange(root, file->filename, content);
			return;
		}


		// Adjusting height
		root->height = 1 + max(getHeight_meta(root->left), getHeight_meta(root->right));
	}

	void commitChange(FileMetadata*& root, string fileName, string content) {
		if (!root)
			return;

		if (fileName < root->filename) {
			commitChange(root->left, fileName, content);
		}
		else if (fileName > root->filename) {
			commitChange(root->right, fileName, content);
		}
		else {
			// We found the file node
			FileVersion* version = new FileVersion(root, content);
			root->currentVersion = version;

			// Store version in this file's version tree, not the global root
			if (!root->versionRoot) {
				root->versionRoot = version;
			}
			else {
				root->versionRoot->insertVersion(root->versionRoot, version);
			}

			return;
		}

		// Update height after recursive call returns
		root->height = 1 + max(getHeight_meta(root->left), getHeight_meta(root->right));
	}

	void searchPatten(FileMetadata* root, string*& strArr, int& index, string pattern) {
		if (!root)
			return;

		if (compare(root->filename, pattern)) {
			strArr[index++] = root->filename;
		}

		searchPatten(root->left, strArr, index, pattern);
		searchPatten(root->right, strArr, index, pattern);
	}

	void searchKeyword(FileMetadata* root, SearchResultNode* arr, int& index, string keyword) {
		if (!root)
			return;

		// Search in left subtree first
		searchKeyword(root->left, arr, index, keyword);

		// Check versions in current file
		root->versionRoot->keywordChecker(root->versionRoot, arr, index, keyword);

		// Search in right subtree
		searchKeyword(root->right, arr, index, keyword);
	}


};

// NOW define the FileVersion constructor that uses FileMetadata
inline FileVersion::FileVersion(FileMetadata*& file, string content) {
	this->filename = file->filename;
	this->content = content;
	this->size = int(content.size());
	this->timestamp = static_cast<long>(time(nullptr));
	this->versionNumber = file->totalVersions + 1;
	this->height = 1;
	left = right = nullptr;

	file->lastModified = static_cast<long>(time(nullptr));
	file->totalSize += this->size;
	file->totalVersions++;
}

// ---------------- Snapshot ----------------
class Snapshot {
private:
	FileVersion* versionCopy(FileVersion* root) {
		if (!root)
			return nullptr;

		FileVersion* temp = new FileVersion();
		temp->filename = root->filename;
		temp->height = root->height;
		temp->size = root->size;
		temp->timestamp = root->timestamp;
		temp->versionNumber = root->versionNumber;
		temp->content = root->content;

		temp->left = versionCopy(root->left);
		temp->right = versionCopy(root->right);

		return temp;
	}

	FileVersion* findVersion(FileVersion* root, long timeStamp) {
		if (!root)
			return nullptr;

		if (timeStamp < root->timestamp) return findVersion(root->left, timeStamp);
		else if (timeStamp > root->timestamp) return findVersion(root->right, timeStamp);
		else
			return root;
	}

	FileMetadata* copyTree(FileMetadata* root) {
		if (!root)
			return nullptr;

		FileMetadata* temp = new FileMetadata(root->filename);
		temp->count = root->count;
		temp->lastModified = root->lastModified;
		temp->totalSize = root->totalSize;
		temp->totalVersions = root->totalVersions;
		temp->height = root->height;
		temp->versionRoot = versionCopy(root->versionRoot);
		temp->currentVersion = findVersion(temp->versionRoot, root->currentVersion->timestamp);

		temp->left = copyTree(root->left);
		temp->right = copyTree(root->right);

		return temp;
	}

public:
	string name;
	FileMetadata* metaRootCopy;
	Snapshot* next;

	Snapshot(string name, FileMetadata* root) {
		this->name = name;
		this->metaRootCopy = copyTree(root);
		next = nullptr;
	}

	Snapshot* finder(Snapshot* root, string name) {
		if (!root)
			return nullptr;

		Snapshot* ptr = root;
		while (ptr && ptr->name != name) {
			ptr = ptr->next;
		}
		return ptr;
	}
};

// ---------------- VersionedFileSystem ----------------
class VersionedFileSystem {
public:
	FileMetadata* fileIndexRoot;
	Snapshot* snapshots;

	VersionedFileSystem() {
		fileIndexRoot = nullptr;
		snapshots = nullptr;
	}

	void createFile(string filename, string content) {
		FileMetadata* file = new FileMetadata(filename);

		if (!fileIndexRoot) {
			fileIndexRoot = file;
			FileVersion* version = new FileVersion(fileIndexRoot, content);
			file->currentVersion = version;
			file->versionRoot = version;
		}
		else {
			fileIndexRoot->insertMetaFile(fileIndexRoot, file, content);
		}
	}

	void commitVersion(string filename, string newContent) {
		if (!fileIndexRoot) {
			cout << "Such file doesn't exist" << endl;
			return;
		}

		FileMetadata* found = fileIndexRoot->search(fileIndexRoot, filename);
		if (!found) {
			cout << "Such file doesn't exist" << endl;
			return;
		}

		fileIndexRoot->commitChange(fileIndexRoot, filename, newContent);
	}

	/*void analyzeFileHistory(string filename) {
		if (!fileIndexRoot) {
			cout << "System contains no file" << endl;
			return;
		}

		FileMetadata* file = findFile(filename);
		if (!file) {
			cout << "No file of such name exists." << endl;
			return;
		}
		else {
			cout << file->totalVersions << endl;
			cout << file->totalSize << endl;

			int sizeDiff = 0;
			int prevSize = 0;
			file->versionRoot->analyzer(file->versionRoot, sizeDiff, prevSize);
		}
	}*/

	void analyzeFileHistory(string filename) {
		if (!fileIndexRoot) {
			cout << "System contains no file" << endl;
			return;
		}

		FileMetadata* file = findFile(filename);
		if (!file) {
			cout << "No file of such name exists." << endl;
			return;
		}
		else {
			cout << "Total Versions: " << file->totalVersions << endl;
			cout << "Total Storage Used: " << file->totalSize << " bytes" << endl;
			cout << "---------------------------------------" << endl;

			int prevSize = 0;
			file->versionRoot->analyzer(file->versionRoot, prevSize);

			cout << "---------------------------------------" << endl;
		}
	}
	void storageAnalysis() {
		if (!fileIndexRoot) {
			cout << "System is empty" << endl;
			return;
		}

		int totalFiles = 0;
		int totalVersion = 0;
		int totalSize = 0;
		string largestFile = fileIndexRoot->filename;

		fileIndexRoot->countFiles(fileIndexRoot, totalFiles, totalSize, totalVersion, largestFile, fileIndexRoot->totalSize);

		cout << "Total Files: " << totalFiles << endl;
		cout << "Total Versions: " << totalVersion << endl;
		cout << "Total Storage Used: " << totalSize << endl;
		cout << "Largest file: " << largestFile << endl;
		cout << "Height of BST: " << fileIndexRoot->height << endl;
	}

	void createSnapshot(string snapshotName) {
		if (!fileIndexRoot)
			return;

		if (!snapshots) {
			snapshots = new Snapshot(snapshotName, fileIndexRoot);
			return;
		}

		Snapshot* newSnap = new Snapshot(snapshotName, fileIndexRoot);
		newSnap->next = snapshots;
		snapshots = newSnap;
	}

	void restoreSnapshot(string snapshotName) {
		if (!snapshots) {
			cout << "No snapshots exist" << endl;
			return;
		}

		Snapshot* toret = snapshots->finder(snapshots, snapshotName);
		if (!toret) {
			cout << "No snapshot with this name found." << endl;
			return;
		}

		fileIndexRoot = toret->metaRootCopy;
		return;
	}

	void printFileVersions(string filename) {
		if (!fileIndexRoot) {
			cout << "System is empty" << endl;
			return;
		}

		FileMetadata* version = fileIndexRoot->search(fileIndexRoot, filename);
		if (!version) {
			cout << "No such file exists" << endl;
			return;
		}

		version->versionRoot->versionPrinting(version->versionRoot);
	}

	void exportFile(string filename, int versionNo, const string& outFileName) {
		if (!fileIndexRoot) {
			cout << "The system is empty" << endl;
			return;
		}
		FileMetadata* file = fileIndexRoot->search(fileIndexRoot, filename);
		if (!file) {
			cout << "No such file exists" << endl;
			return;
		}

		FileVersion* version = file->versionRoot->versionChecker(file->versionRoot, versionNo);
		if (!version) {
			cout << "No such version exists" << endl;
			return;
		}

		ofstream myfile;
		myfile.open(outFileName);
		if (myfile.is_open()) {
			// Write only the content (test expects this)
			myfile << version->content;
			myfile.close();
		}
		else {
			cout << "Error opening the file" << endl;
			return;
		}
	}

	string* searchFiles(string pattern) {
		if (!fileIndexRoot)
			return nullptr;

		int totalFile = 0;
		int x = 0;
		int y = 0;
		string s;
		fileIndexRoot->countFiles(fileIndexRoot, totalFile, x, y, s);

		// If no files, return nullptr
		if (totalFile == 0)
			return nullptr;

		string* str = new string[totalFile]();
		int index = 0;
		fileIndexRoot->searchPatten(fileIndexRoot, str, index, pattern);

		// If no matches found, return nullptr
		if (index == 0)
			return nullptr;

		return str;
	}

	SearchResultNode* searchContent(string keyword) {
		if (!fileIndexRoot)
			return nullptr;

		int totalFile = 0;
		int totalVersion = 0;
		int totalSize = 0;
		string largest;

		// Get total versions across all files
		fileIndexRoot->countFiles(fileIndexRoot, totalFile, totalSize, totalVersion, largest);

		// Allocate array for total versions (not totalFile * totalVersion)
		SearchResultNode* arr = new SearchResultNode[totalVersion]();
		int index = 0;

		fileIndexRoot->searchKeyword(fileIndexRoot, arr, index, keyword);

		return arr;
	}

	FileVersion* getVersion(string filename, long timestamp) {
		if (!fileIndexRoot)
			return nullptr;

		FileMetadata* meta = findFile(filename);
		if (!meta) {
			cout << "No such file exists" << endl;
			return nullptr;
		}

		// First try to find exact match
		FileVersion* exactMatch = meta->versionRoot->findVersion_exact(meta->versionRoot, timestamp);

		if (exactMatch) {
			return exactMatch;  // Return exact match if found
		}

		// If no exact match, find closest
		int diff = INT_MAX;
		return meta->versionRoot->findVersion_closest(meta->versionRoot, timestamp, diff);
	}


	FileMetadata* findFile(string filename) {
		if (!fileIndexRoot)
			return nullptr;

		return fileIndexRoot->search(fileIndexRoot, filename);
	}

	void listSnapshots() {
		if (!snapshots) {
			cout << "No snapshots" << endl;
			return;
		}

		Snapshot* ptr = snapshots;
		while (ptr) {
			cout << ptr->name << endl;
			ptr = ptr->next;
		}
		return;
	}

	long getLatestTimestamp(const string& filename) {
		FileMetadata* meta = findFile(filename);
		if (!meta || !meta->currentVersion)
			return -1;
		return meta->currentVersion->timestamp;
	}


	// Deletes ALL versions of a file from the AVL tree
	void deleteAllVersions(FileVersion*& root) {
		if (!root)
			return;

		// recursively delete left + right subtree first
		deleteAllVersions(root->left);
		deleteAllVersions(root->right);

		// delete the root itself
		delete root;
		root = nullptr;
	}

	// Finds the leftmost node in the right subtree (in-order successor)
	FileMetadata* leftmostInRightSubtree(FileMetadata* root) {
		if (!root)
			return nullptr;

		while (root->left) {
			root = root->left;
		}

		return root;
	}

	// Deleting the file from metadata BST
	FileMetadata* deleteFileinMeta(FileMetadata*& root, string filename) {
		if (!root)
			return nullptr;

		if (filename < root->filename) {
			root->left = deleteFileinMeta(root->left, filename);
		}
		else if (filename > root->filename) {
			root->right = deleteFileinMeta(root->right, filename);
		}
		else {
			// Deleting all the versions of this file first
			deleteAllVersions(root->versionRoot);

			// Case 1: Leaf node
			if (!root->left && !root->right) {
				delete root;
				return nullptr;
			}

			// Case 2: One child
			if (!root->left) {
				FileMetadata* child = root->right;
				delete root;
				return child;
			}
			else if (!root->right) {
				FileMetadata* child = root->left;
				delete root;
				return child;
			}

			// Case 3: Two children
			// Find the leftmost node in the right subtree
			FileMetadata* successor = leftmostInRightSubtree(root->right);

			// Swap metadata (including version roots)
			swap(root->count, successor->count);
			swap(root->currentVersion, successor->currentVersion);
			swap(root->filename, successor->filename);
			swap(root->lastModified, successor->lastModified);
			swap(root->totalSize, successor->totalSize);
			swap(root->totalVersions, successor->totalVersions);
			swap(root->versionRoot, successor->versionRoot);

			// Recursively delete the successor
			root->right = deleteFileinMeta(root->right, successor->filename);
		}

		return root;
	}


	void deleteFile(string filename) {
		// if the system is empty
		if (!fileIndexRoot) {
			cout << "No file in the system" << endl;
			return;
		}

		// Checking if the file even exists or not
		if (!findFile(filename)) {
			cout << "No file with such name exists" << endl;
			return;
		}

		// Proceeding to delete the file from the BST and all its versions
		fileIndexRoot = deleteFileinMeta(fileIndexRoot, filename);
		// Removed cout to make deletion silent for tests
	}


	// Saving to disk
	void saveFileHelper_version(FileVersion* root, ofstream& myfile) {
		if (!root)
			return;

		saveFileHelper_version(root->left, myfile);
		// Writing to file the meta data
		myfile << "~Name^" << root->filename << '\n';
		myfile << "~Content^" << root->content << '\n';
		saveFileHelper_version(root->right, myfile);
	}

	void saveFileHelper_meta(FileMetadata* root, ofstream& myfile) {
		if (!root) {
			return;
		}
		saveFileHelper_meta(root->left, myfile);

		// Writing to file
		saveFileHelper_version(root->versionRoot, myfile);

		saveFileHelper_meta(root->right, myfile);

	}

	// Saving data to the file
	void saveToDisk(string outfile) {
		// IF the system is empty
		if (!fileIndexRoot) {
			cout << "No file in the system" << endl;
			return;
		}

		ofstream myfile;
		myfile.open(outfile);
		if (!myfile.is_open()) {
			cout << "Error in opening the file" << endl;
			return;
		}

		saveFileHelper_meta(fileIndexRoot, myfile);

		myfile.close();

	}


	// Loading data from the file
	void loadFromFile(string filename) {
		ifstream myfile(filename);
		if (!myfile.is_open()) {
			cout << "Couldn't open the file" << endl;
			return;
		}

		string name = "";
		string content = "";
		string data = "";
		char ch;

		while (myfile.get(ch)) {
			if (ch == '~') {
				data = "";
				// Read the tag (Name or Content)
				while (myfile.get(ch) && ch != '^') {
					data += ch;
				}

				if (data == "Name") {
					name = "";
					// Read until newline
					while (myfile.get(ch) && ch != '\n') {
						name += ch;
					}
				}
				else if (data == "Content") {
					content = "";
					// Read until newline
					while (myfile.get(ch) && ch != '\n') {
						content += ch;
					}

					// Create file when both name and content are ready
					if (!name.empty() && !content.empty()) {
						createFile(name, content);
						name = "";
						content = "";
					}
				}
			}
		}
		myfile.close();
	}
};