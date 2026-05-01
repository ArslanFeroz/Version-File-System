#include <iostream>
#include <string>
#include <ctime>
#include <thread>
#include <chrono>
using namespace std;

// Include your header file here
#include "../Project3/Header.h"

void delay()
{
    std::this_thread::sleep_for(std::chrono::milliseconds(150ms));
}

int main()
{
    VersionedFileSystem vfs;

    cout << "=== TESTING FILE OPERATIONS ===" << endl;

    // 1. Create File
    delay();
    vfs.createFile("DEATHNOTE", "");
    delay();
    vfs.createFile("The GOAT", "Ronaldo is good");
    delay();
    vfs.createFile("The GOAT 2.0", "MESSI MESSI MESSIIIII!!!!!!(GOAT) ^o^");
    delay();
    vfs.createFile("TAs Note", "Sir Shams is goated!!");
    delay();
    vfs.createFile("...", "I will give TA a chocolate :D");
    delay();
    vfs.createFile("project_readme.txt", "This is version 1 of readme");
    delay();
    vfs.createFile("config.ini", "setting1=true");
    delay();
    vfs.createFile("data.log", "Log entry 1");

    cout << "\n=== TESTING COMMIT NEW VERSION ===" << endl;

    // 2. Commit New Version
    delay();
    vfs.commitVersion("The GOAT", "But...MESSI IS THE GOAT!!");
    delay();
    vfs.commitVersion("TAs Note", "Sir Shams is goated!!...\nand sir Shehreyar too :)");
    delay();
    vfs.commitVersion("project_readme.txt", "This is version 2 with more details");
    delay();
    vfs.commitVersion("project_readme.txt", "This is version 3 with even more info");
    delay();
    vfs.commitVersion("config.ini", "setting1=true\nsetting2=false");
    delay();
    vfs.commitVersion("data.log", "Log entry 1\nLog entry 2");
    delay();
    vfs.commitVersion("data.log", "Log entry 1\nLog entry 2\nLog entry 3");

    cout << "\n=== TESTING PRINT FILE VERSIONS ===" << endl;

    // 3. Print File Versions
    vfs.printFileVersions("project_readme.txt");
    vfs.printFileVersions("The GOAT");

    cout << "\n=== TESTING FILE HISTORY ANALYSIS ===" << endl;

    // 4. Analyze File History (Version Statistics)
    vfs.analyzeFileHistory("project_readme.txt");
    vfs.analyzeFileHistory("data.log");

    cout << "\n=== TESTING STORAGE ANALYSIS ===" << endl;

    // 5. Storage Analysis
    vfs.storageAnalysis();

    cout << "\n=== TESTING SEARCH FILES ===" << endl;

    // 6. Search Files (filename pattern)
    string* results = vfs.searchFiles(".txt");
    if (results != NULL) {
        cout << "Files matching 'project':" << endl;
        for (int i = 0; results[i] != ""; i++) {
            cout << "  - " << results[i] << endl;
        }
        delete[] results;
    }

    cout << "\n=== TESTING SEARCH CONTENT ===" << endl;

    // 7. Search Content (keyword)
    SearchResultNode* contentResults = vfs.searchContent("MESSI");
    if (contentResults != nullptr) {
        cout << "Files containing 'goat':" << endl;
        for (int i = 0; contentResults[i].filename != ""; i++) {
            cout << "  - " << contentResults[i].filename
                << " (v" << contentResults[i].versionNumber << ")" << endl;
        }
        delete[] contentResults;
    }

    cout << "\n=== TESTING GET VERSION BY TIMESTAMP ===" << endl;

    // 8. Retrieve Version by timestamp
    long currentTime = time(0);
    FileVersion* version = vfs.getVersion("project_readme.txt", currentTime);
    if (version != nullptr) {
        cout << "Retrieved version for project_readme.txt:" << endl;
        cout << "  Version: " << version->versionNumber << endl;
        cout << "  Content: " << version->content << endl;
    }

    cout << "\n=== TESTING SNAPSHOT SYSTEM ===" << endl;

    // 9. Create Snapshot
    vfs.createSnapshot("backup_after_initial_edits");

    // Make more changes
    delay();
    vfs.commitVersion("DEATHNOTE", "Light Yagami's notebook - Page 2");
    delay();
    vfs.createFile("new_file.txt", "Created after snapshot");

    // 10. List Snapshots
    vfs.listSnapshots();

    cout << "\n=== TESTING EXPORT FILE ===" << endl;

    // 11. Export File
    vfs.exportFile("project_readme.txt", 2, "data1.txt");
    vfs.exportFile("The GOAT", 2, "data2.txt");

    cout << "\n=== TESTING RESTORE SNAPSHOT ===" << endl;

    // 12. Restore Snapshot
    vfs.restoreSnapshot("backup_after_initial_edits");

    cout << "\n=== TESTING SAVE TO DISK ===" << endl;

    // 13. Save to disk
    string filename = "filesystem_backup.txt";  // or any extension
    vfs.saveToDisk(filename);

    cout << "\n=== TESTING DELETE FILE ===" << endl;

    // 14. Delete File
    vfs.deleteFile("...");
    vfs.deleteFile("DEATHNOTE");

    cout << "\n=== FINAL STORAGE ANALYSIS ===" << endl;

    // Final storage analysis after deletions
    vfs.storageAnalysis();

    cout << "\n=== TESTING LOAD FROM FILE ===" << endl;

    //// 15. Load from file (testing persistence)
    VersionedFileSystem vfs2;
    vfs2.loadFromFile(filename);

    cout << "\n=== LOADED SYSTEM ANALYSIS ===" << endl;
    vfs2.storageAnalysis();

    cout << "\n=== TESTING EDGE CASES ===" << endl;

    // Edge cases
    // Handle all edge cases

    cout << "\n=== ALL TESTS COMPLETED ===" << endl;

    //return 0;
}





//
//// Include your header file here
//#include "../Project1/Question_3.h"
//
//void delay()
//{
//    std::this_thread::sleep_for(std::chrono::milliseconds(150ms));
//}
//
//int main()
//{
//    VersionedFileSystem vfs;
//
//    cout << "=== TESTING FILE OPERATIONS ===" << endl;
//
//    // 1. Create File
//    delay();
//    vfs.createFile("DEATHNOTE", "");
//    delay();
//    vfs.createFile("The GOAT", "Ronaldo is good");
//    delay();
//    vfs.createFile("The GOAT 2.0", "MESSI MESSI MESSIIIII!!!!!!(GOAT) ^o^");
//    delay();
//    vfs.createFile("TAs Note", "Sir Shams is goated!!");
//    delay();
//    vfs.createFile("...", "I will give TA a chocolate :D");
//    delay();
//    vfs.createFile("project_readme.txt", "This is version 1 of readme");
//    delay();
//    vfs.createFile("config.ini", "setting1=true");
//    delay();
//    vfs.createFile("data.log", "Log entry 1");
//
//    cout << "\n=== TESTING COMMIT NEW VERSION ===" << endl;
//
//    // 2. Commit New Version
//    delay();
//    vfs.commitVersion("The GOAT", "But...MESSI IS THE GOAT!!");
//    delay();
//    vfs.commitVersion("TAs Note", "Sir Shams is goated!!...\nand sir Shehreyar too :)");
//    delay();
//    vfs.commitVersion("project_readme.txt", "This is version 2 with more details");
//    delay();
//    vfs.commitVersion("project_readme.txt", "This is version 3 with even more info");
//    delay();
//    vfs.commitVersion("config.ini", "setting1=true\nsetting2=false");
//    delay();
//    vfs.commitVersion("data.log", "Log entry 1\nLog entry 2");
//    delay();
//    vfs.commitVersion("data.log", "Log entry 1\nLog entry 2\nLog entry 3");
//
//    cout << "\n=== TESTING PRINT FILE VERSIONS ===" << endl;
//
//    // 3. Print File Versions
//    vfs.printFileVersions("project_readme.txt");
//    vfs.printFileVersions("The GOAT");
//
//    cout << "\n=== TESTING FILE HISTORY ANALYSIS ===" << endl;
//
//    // 4. Analyze File History (Version Statistics)
//    vfs.analyzeFileHistory("project_readme.txt");
//    vfs.analyzeFileHistory("data.log");
//
//    cout << "\n=== TESTING STORAGE ANALYSIS ===" << endl;
//
//    // 5. Storage Analysis
//    vfs.storageAnalysis();
//
//    cout << "\n=== TESTING SEARCH FILES ===" << endl;
//
//    // 6. Search Files (filename pattern)
//    string* results = vfs.searchFiles(".txt");
//    if (results != NULL) {
//        cout << "Files matching 'project':" << endl;
//        for (int i = 0; results[i] != ""; i++) {
//            cout << "  - " << results[i] << endl;
//        }
//        delete[] results;
//    }
//
//    cout << "\n=== TESTING SEARCH CONTENT ===" << endl;
//
//    // 7. Search Content (keyword)
//    SearchResultNode* contentResults = vfs.searchContent("MESSI");
//    if (contentResults != nullptr) {
//        cout << "Files containing 'goat':" << endl;
//        for (int i = 0; contentResults[i].filename != ""; i++) {
//            cout << "  - " << contentResults[i].filename
//                << " (v" << contentResults[i].versionNumber << ")" << endl;
//        }
//        delete[] contentResults;
//    }
//
//    cout << "\n=== TESTING GET VERSION BY TIMESTAMP ===" << endl;
//
//    // 8. Retrieve Version by timestamp
//    long currentTime = time(0);
//    FileVersion* version = vfs.getVersion("project_readme.txt", currentTime);
//    if (version != nullptr) {
//        cout << "Retrieved version for project_readme.txt:" << endl;
//        cout << "  Version: " << version->versionNumber << endl;
//        cout << "  Content: " << version->content << endl;
//    }
//
//    cout << "\n=== TESTING SNAPSHOT SYSTEM ===" << endl;
//
//    // 9. Create Snapshot
//    vfs.createSnapshot("backup_after_initial_edits");
//
//    // Make more changes
//    delay();
//    vfs.commitVersion("DEATHNOTE", "Light Yagami's notebook - Page 2");
//    delay();
//    vfs.createFile("new_file.txt", "Created after snapshot");
//
//    // 10. List Snapshots
//    vfs.listSnapshots();
//
//    cout << "\n=== TESTING EXPORT FILE ===" << endl;
//
//    //// 11. Export File
//    //vfs.exportFile("project_readme.txt", 2, "exported_readme_v2.txt");
//    //vfs.exportFile("The GOAT", 2, "exported_goat.txt");
//
//    cout << "\n=== TESTING RESTORE SNAPSHOT ===" << endl;
//
//    // 12. Restore Snapshot
//    vfs.restoreSnapshot("backup_after_initial_edits");
//
//    cout << "\n=== TESTING SAVE TO DISK ===" << endl;
//
//    //// 13. Save to disk
//    //string filename = "filesystem_backup.txt";  // or any extension
//    //vfs.saveToDisk(filename);
//
//    cout << "\n=== TESTING DELETE FILE ===" << endl;
//
//    //// 14. Delete File
//    //vfs.deleteFile("...");
//    //vfs.deleteFile("DEATHNOTE");
//
//    cout << "\n=== FINAL STORAGE ANALYSIS ===" << endl;
//
//    // Final storage analysis after deletions
//    vfs.storageAnalysis();
//
//    //cout << "\n=== TESTING LOAD FROM FILE ===" << endl;
//
//    //// 15. Load from file (testing persistence)
//    //VersionedFileSystem vfs2;
//    //vfs2.loadFromFile(filename);
//
//    //cout << "\n=== LOADED SYSTEM ANALYSIS ===" << endl;
//    //vfs2.storageAnalysis();
//
//    cout << "\n=== TESTING EDGE CASES ===" << endl;
//
//    // Edge cases
//    // Handle all edge cases
//
//    cout << "\n=== ALL TESTS COMPLETED ===" << endl;
//
//    return 0;
//}




//int main() {
//    cout << "==========================================\n";
//    cout << "  LIBRARY MANAGEMENT SYSTEM - DEMO\n";
//    cout << "==========================================\n\n";
//
//    // Initialize trees
//    MemberNode* memberRoot = nullptr;
//    BookNode* bookRoot = nullptr;
//
//    // ============================================
//    // TASK 1: MEMBER MANAGEMENT
//    // ============================================
//    cout << "\n--- MEMBER MANAGEMENT ---\n\n";
//
//    // 1. Add Multiple Members (at least 10)
//    cout << "1. Adding Members:\n";
//    Member m1 = { "John", "Doe", "123 Main St", 0, "15/03/1990" };
//    Member m2 = { "Jane", "Smith", "456 Oak Ave", 0, "22/07/1985" };
//    Member m3 = { "Alice", "Johnson", "789 Pine Rd", 0, "10/11/1992" };
//    Member m4 = { "Bob", "Williams", "321 Elm St", 0, "05/04/1988" };
//    Member m5 = { "Charlie", "Brown", "654 Maple Dr", 0, "18/09/1995" };
//    Member m6 = { "Diana", "Davis", "987 Cedar Ln", 0, "30/12/1991" };
//    Member m7 = { "Eve", "Miller", "147 Birch Ct", 0, "25/06/1987" };
//    Member m8 = { "Frank", "Wilson", "258 Spruce Ave", 0, "12/01/1993" };
//    Member m9 = { "Grace", "Moore", "369 Willow St", 0, "08/08/1989" };
//    Member m10 = { "Henry", "Taylor", "741 Ash Blvd", 0, "14/02/1994" };
//    Member m11 = { "John", "Smith", "852 Oak Park", 0, "20/05/1990" }; // Duplicate name
//    Member m12 = { "Alice", "Brown", "963 Pine Plaza", 0, "17/03/1996" };
//
//    memberRoot = insertMember(memberRoot, m1);
//    memberRoot = insertMember(memberRoot, m2);
//    memberRoot = insertMember(memberRoot, m3);
//    memberRoot = insertMember(memberRoot, m4);
//    memberRoot = insertMember(memberRoot, m5);
//    memberRoot = insertMember(memberRoot, m6);
//    memberRoot = insertMember(memberRoot, m7);
//    memberRoot = insertMember(memberRoot, m8);
//    memberRoot = insertMember(memberRoot, m9);
//    memberRoot = insertMember(memberRoot, m10);
//    memberRoot = insertMember(memberRoot, m11);
//    memberRoot = insertMember(memberRoot, m12);
//    cout << "12 members added successfully!\n\n";
//
//    // 2. Search Member by ID
//    cout << "2. Search Member by ID (1003):\n";
//    // searchMemberByID(memberRoot, 1003);
//    cout << "\n";
//
//    // 3. Search Member by Name (handle duplicates)
//    cout << "3. Search Members by Name (John):\n";
//    // searchMemberByName(memberRoot, "John", "Smith");
//    cout << "\n";
//
//    // 4. Search Members with No Books Issued
//    cout << "4. Members with No Books Issued:\n";
//    // searchMembersWithNoBooks(memberRoot);
//    cout << "\n";
//
//    // ============================================
//    // TASK 2: BOOK MANAGEMENT
//    // ============================================
//    cout << "\n--- BOOK MANAGEMENT ---\n\n";
//
//    // 1. Add Multiple Books (at least 10)
//    cout << "1. Adding Books:\n";
//    Book b1 = { "978-0-134-68599-1", "Clean Code", 1, 0 };
//    Book b2 = { "978-0-201-61622-4", "The Pragmatic Programmer", 1, 0 }; // Same priority
//    Book b3 = { "978-0-596-00712-7", "Design Patterns", 2, 0 };
//    Book b4 = { "978-0-321-12521-7", "Algorithms", 3, 0 };
//    Book b5 = { "978-1-449-35573-9", "Learning Python", 2, 0 }; // Same priority as b3
//    Book b6 = { "978-0-132-35088-4", "Clean Architecture", 1, 0 }; // Same priority as b1, b2
//    Book b7 = { "978-0-13-468599-7", "Refactoring", 4, 0 };
//    Book b8 = { "978-0-262-03384-8", "Introduction to Algorithms", 5, 0 };
//    Book b9 = { "978-1-491-95027-2", "Head First Design Patterns", 3, 0 }; // Same priority as b4
//    Book b10 = { "978-0-321-57351-5", "Effective Java", 2, 0 }; // Same priority as b3, b5
//    Book b11 = { "978-0-596-51774-8", "JavaScript: The Good Parts", 6, 0 };
//    Book b12 = { "978-1-449-31933-9", "Python Crash Course", 4, 0 }; // Same priority as b7
//
//    bookRoot = insertBook(bookRoot, b1);
//    bookRoot = insertBook(bookRoot, b2);
//    bookRoot = insertBook(bookRoot, b3);
//    bookRoot = insertBook(bookRoot, b4);
//    bookRoot = insertBook(bookRoot, b5);
//    bookRoot = insertBook(bookRoot, b6);
//    bookRoot = insertBook(bookRoot, b7);
//    bookRoot = insertBook(bookRoot, b8);
//    bookRoot = insertBook(bookRoot, b9);
//    bookRoot = insertBook(bookRoot, b10);
//    bookRoot = insertBook(bookRoot, b11);
//    bookRoot = insertBook(bookRoot, b12);
//    cout << "12 books added successfully!\n\n";
//
//    // 2. Print Book Queue (In-order traversal by priority)
//    cout << "2. Book Queue (Ascending Priority):\n";
//    // printBookQueue(bookRoot);
//    cout << "\n";
//
//    // 3. Find Most Demanded Book
//    cout << "3. Most Demanded Book (Lowest Priority Value):\n";
//    // findMostDemandedBook(bookRoot);
//    cout << "\n";
//
//    // 4. Count Total Books
//    cout << "4. Total Books in System:\n";
//    // countTotalBooks(bookRoot);
//    cout << "\n";
//
//    // ============================================
//    // BOOK ISSUING AND RETURNING
//    // ============================================
//    cout << "\n--- BOOK ISSUING & RETURNING ---\n\n";
//
//    // Issue some books to members
//    cout << "1. Issuing Books to Members:\n";
//    // issueBook(bookRoot, memberRoot, "978-0-134-68599-1", 1000); // John Doe
//    // issueBook(bookRoot, memberRoot, "978-0-201-61622-4", 1001); // Jane Smith
//    // issueBook(bookRoot, memberRoot, "978-0-596-00712-7", 1000); // John Doe
//    // issueBook(bookRoot, memberRoot, "978-0-321-12521-7", 1002); // Alice Johnson
//    // issueBook(bookRoot, memberRoot, "978-1-449-35573-9", 1003); // Bob Williams
//    cout << "Books issued!\n\n";
//
//    // 5. Find Books by Member
//    cout << "2. Books Issued to Member ID 1000:\n";
//    // findBooksByMember(bookRoot, 1000);
//    cout << "\n";
//
//    // 6. Return Book
//    cout << "3. Returning Book (ISBN: 978-0-201-61622-4):\n";
//    // returnBook(bookRoot, memberRoot, "978-0-201-61622-4");
//    cout << "\n";
//
//    // 7. Display All Returned Books
//    cout << "4. All Returned Books:\n";
//    // displayAllReturnedBooks(bookRoot);
//    cout << "\n";
//
//    // ============================================
//    // ADVANCED OPERATIONS
//    // ============================================
//    cout << "\n--- ADVANCED OPERATIONS ---\n\n";
//
//    // 8. Search Books by Priority Range
//    cout << "1. Books with Priority Range [2-4]:\n";
//    // searchBooksByPriorityRange(bookRoot, 2, 4);
//    cout << "\n";
//
//    // 9. Update Book Priority
//    cout << "2. Updating Book Priority (ISBN: 978-0-262-03384-8, New Priority: 1):\n";
//    // updateBookPriority(bookRoot, "978-0-262-03384-8", 1);
//    cout << "\n";
//
//    // 10. Transfer Issued Books
//    cout << "3. Transferring Books from Member 1000 to Member 1005:\n";
//    // transferIssuedBooks(memberRoot, bookRoot, 1000, 1005);
//    cout << "\n";
//
//    // 11. Clear Returned Books
//    cout << "4. Clearing All Returned Books:\n";
//    // clearReturnedBooks(bookRoot);
//    cout << "\n";
//
//    // ============================================
//    // DELETION OPERATIONS
//    // ============================================
//    cout << "\n--- DELETION OPERATIONS ---\n\n";
//
//    // 12. Try to delete member with issued books (should fail)
//    cout << "1. Attempting to Delete Member with Issued Books (ID: 1000):\n";
//    // memberRoot = deleteMember(memberRoot, 1000);
//    cout << "\n";
//
//    // 13. Delete member without issued books (should succeed)
//    cout << "2. Deleting Member without Issued Books (ID: 1011):\n";
//    // memberRoot = deleteMember(memberRoot, 1011);
//    cout << "\n";
//
//    // ============================================
//    // PRE-ORDER TRAVERSAL & VERIFICATION
//    // ============================================
//    cout << "\n--- PRE-ORDER TRAVERSAL ---\n\n";
//
//    cout << "1. Member Tree Pre-Order Traversal:\n";
//    // preOrderMember(memberRoot);
//    cout << "\n";
//
//    cout << "2. Book Tree Pre-Order Traversal:\n";
//    // preOrderBook(bookRoot);
//    cout << "\n";
//
//    // ============================================
//    // EDGE CASES
//    // ============================================
//    cout << "\n--- EDGE CASES ---\n\n";
//
//    // Test with empty operations
//    cout << "1. Search in Empty Member Tree:\n";
//    MemberNode* emptyMemberTree = nullptr;
//    // searchMemberByID(emptyMemberTree, 1000);
//    cout << "\n";
//
//    cout << "2. Find Most Demanded Book in Empty Book Tree:\n";
//    BookNode* emptyBookTree = nullptr;
//    // findMostDemandedBook(emptyBookTree);
//    cout << "\n";
//
//    // Test duplicate insertions
//    cout << "3. Attempting Duplicate Member Insertion (Same ID):\n";
//    Member duplicate = { "Test", "User", "Test Address", 0, "01/01/2000" };
//    // This should handle duplicate IDs gracefully
//    // memberRoot = insertMember(memberRoot, duplicate);
//    cout << "\n";
//
//    cout << "4. Attempting Duplicate Book Insertion (Same ISBN, Same Priority):\n";
//    Book dupBook = { "978-0-134-68599-1", "Duplicate Book", 1, 0 };
//    // This should add to linked list at same priority node
//    // bookRoot = insertBook(bookRoot, dupBook);
//    cout << "\n";
//
//    // ============================================
//    // FINAL STATISTICS
//    // ============================================
//    cout << "\n--- FINAL STATISTICS ---\n\n";
//
//    cout << "Total Members in System: ";
//    // countTotalMembers(memberRoot);
//    cout << "\n";
//
//    cout << "Total Books in System: ";
//    // countTotalBooks(bookRoot);
//    cout << "\n";
//
//    cout << "Members with Issued Books: ";
//    // countMembersWithBooks(memberRoot);
//    cout << "\n";
//
//    cout << "Books Currently Issued: ";
//    // countIssuedBooks(bookRoot);
//    cout << "\n";
//
//    cout << "\n==========================================\n";
//    cout << "  DEMO COMPLETED SUCCESSFULLY!\n";
//    cout << "==========================================\n";
//
//    // Cleanup (optional)
//    // deleteTree(memberRoot);
//    // deleteTree(bookRoot);
//
//    return 0;
//}