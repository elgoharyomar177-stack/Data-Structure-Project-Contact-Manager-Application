#include <iostream>
#include <string>
#include <unordered_map>
#include <stack>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;


// ==========================================
// 1. PERSON 1: CONTACT CLASS
// ==========================================

class Contact_GX {
public:

    string name;
    string phone;
    string email;

    // Pointers for the Doubly Linked List
    Contact_GX* prev;
    Contact_GX* next;

    // Constructor
    Contact_GX(string n, string p, string e) {
        name = n;
        phone = p;
        email = e;

        prev = nullptr;
        next = nullptr;
    }
};


// ==========================================
// 2. PERSON 1: HASH TABLE CLASS
// ==========================================

class HashTable_GX {
private:

    // Phone number -> Contact pointer
    unordered_map<string, Contact_GX*> phoneTable;

public:
    // Check if a phone number already exists


    bool phoneExists(const string& phone) {
        return phoneTable.find(phone) != phoneTable.end();
    }
    // Insert a new contact into the Hash Table


    bool insertPhone(Contact_GX* contact) {
        if (contact == nullptr) {
            return false;
        }

        if (phoneExists(contact->phone)) {
            cout << "Phone number already exists!" << endl;
            return false;
        }

        phoneTable[contact->phone] = contact;
        return true;

    }    // Search for a contact using its phone number


    Contact_GX* searchPhone(const string& phone) {
        auto it = phoneTable.find(phone);

        if (it != phoneTable.end()) {
            return it->second;
        }

        return nullptr;
    }
    // Delete a contact from the Hash Table


    bool deletePhone(const string& phone) {
        auto it = phoneTable.find(phone);

        if (it == phoneTable.end()) {
            return false;
        }

        phoneTable.erase(it);
        return true;
    }
    // Update a contact's phone number

    bool updatePhone(const string& oldPhone, const string& newPhone) {
        auto it = phoneTable.find(oldPhone);
        // Check if the old phone exists

        if (it == phoneTable.end()) {
            return false;
        }
        // Check if the new phone belongs to another contact

        if (oldPhone != newPhone && phoneExists(newPhone)) {
            cout << "New phone number already exists!" << endl;
            return false;
        }
        // Get the contact pointer

        Contact_GX* contact = it->second;
        // If the phone number is unchanged

        if (oldPhone == newPhone) {
            return true;
        }
        // Insert the new phone number


        phoneTable[newPhone] = contact;
        phoneTable.erase(oldPhone);         // Remove the old phone number

        contact->phone = newPhone;         // Update the actual Contact object


        return true;
    }
    // Get the number of contacts indexed

    int size() const {
        return static_cast<int>(phoneTable.size());
    }
    // Check if the Hash Table is empty

    bool isEmpty() const {
        return phoneTable.empty();
    }
    // Remove all entries from the Hash Table

    void clear() {
        phoneTable.clear();
    }
};


// ==========================================
// 3. PERSON 1: UNDO STACK
// ==========================================
// The types of actions we can undo

enum class ActionType_GX {
    ADD,
    DELETE
};
// Stores the information needed to undo an action

struct Action_GX {

    ActionType_GX type;

    string name;
    string phone;
    string email;

    Action_GX() {
        type = ActionType_GX::ADD;
        name = "";
        phone = "";
        email = "";
    }

    Action_GX(ActionType_GX t, string n, string p, string e) {
        type = t;
        name = n;
        phone = p;
        email = e;
    }
};
// Stack class for storing recent actions

class UndoStack_GX {
private:

    stack<Action_GX> actions;

public:
    // Push a new action into the stack

    void pushAction(const Action_GX& action) {
        actions.push(action);
    }
    // Store an ADD action

    void pushAdd(const string& name, const string& phone, const string& email) {
        Action_GX action(ActionType_GX::ADD, name, phone, email);
        actions.push(action);
    }
    // Store a DELETE action

    void pushDelete(const string& name, const string& phone, const string& email) {
        Action_GX action(ActionType_GX::DELETE, name, phone, email);
        actions.push(action);
    }
    // Get and remove the most recent action

    bool popAction(Action_GX& action) {
        if (actions.empty()) {
            return false;
        }

        action = actions.top();
        actions.pop();

        return true;
    }
    // Check if the stack is empty

    bool isEmpty() const {
        return actions.empty();
    }
    // Return the number of stored actions

    int size() const {
        return static_cast<int>(actions.size());
    }
    // Remove all stored actions

    void clear() {
        while (!actions.empty()) {
            actions.pop();
        }
    }
};


// ==========================================
// 4. PERSON 2: BINARY SEARCH TREE (BST)
// ==========================================

class BST_GX {
private:

    struct BSTNode_GX {
        Contact_GX* contact;
        BSTNode_GX* left;
        BSTNode_GX* right;

        explicit BSTNode_GX(Contact_GX* c) {
            contact = c;
            left = nullptr;
            right = nullptr;
        }
    };

    BSTNode_GX* root;

    // Convert names to lowercase so name searches are case-insensitive.
    static string normalizeName(const string& name) {
        string result = name;

        for (char& ch : result) {
            ch = static_cast<char>(
                tolower(static_cast<unsigned char>(ch))
                );
        }

        return result;
    }

    // The tree is ordered by normalized name, then by phone.
    // The phone is used as a tie-breaker so duplicate names are supported.
    static bool comesBefore(
        const Contact_GX* first,
        const Contact_GX* second
    ) {
        string firstName = normalizeName(first->name);
        string secondName = normalizeName(second->name);

        if (firstName != secondName) {
            return firstName < secondName;
        }

        return first->phone < second->phone;
    }

    bool insertNode(BSTNode_GX*& node, Contact_GX* contact) {
        if (node == nullptr) {
            node = new BSTNode_GX(contact);
            return true;
        }

        if (node->contact == contact) {
            return false;
        }

        if (comesBefore(contact, node->contact)) {
            return insertNode(node->left, contact);
        }

        return insertNode(node->right, contact);
    }

    static BSTNode_GX* minimumNode(BSTNode_GX* node) {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }

        return node;
    }

    // Deletes a BST node only. It never deletes the Contact object.
    bool deleteNodeHelper(
        BSTNode_GX*& node,
        const string& normalizedName,
        const string& phone
    ) {
        if (node == nullptr) {
            return false;
        }

        string nodeName = normalizeName(node->contact->name);

        if (normalizedName < nodeName ||
            (normalizedName == nodeName && phone < node->contact->phone)) {
            return deleteNodeHelper(node->left, normalizedName, phone);
        }

        if (normalizedName > nodeName ||
            (normalizedName == nodeName && phone > node->contact->phone)) {
            return deleteNodeHelper(node->right, normalizedName, phone);
        }

        // Case 1: no children
        if (node->left == nullptr && node->right == nullptr) {
            delete node;
            node = nullptr;
            return true;
        }

        // Case 2: one child
        if (node->left == nullptr) {
            BSTNode_GX* oldNode = node;
            node = node->right;
            delete oldNode;
            return true;
        }

        if (node->right == nullptr) {
            BSTNode_GX* oldNode = node;
            node = node->left;
            delete oldNode;
            return true;
        }

        // Case 3: two children
        BSTNode_GX* successor = minimumNode(node->right);

        // Copy only the Contact pointer, not the Contact object.
        node->contact = successor->contact;

        // Remove the successor node from the right subtree.
        return deleteNodeHelper(
            node->right,
            normalizeName(successor->contact->name),
            successor->contact->phone
        );
    }

    // Finds all contacts whose complete names match the requested name.
    void searchNameHelper(
        BSTNode_GX* node,
        const string& target,
        vector<Contact_GX*>& matches
    ) const {
        if (node == nullptr) {
            return;
        }

        string nodeName = normalizeName(node->contact->name);

        if (target <= nodeName) {
            searchNameHelper(node->left, target, matches);
        }

        if (target == nodeName) {
            matches.push_back(node->contact);
        }

        if (target >= nodeName) {
            searchNameHelper(node->right, target, matches);
        }
    }

    void inorderHelper(
        BSTNode_GX* node,
        vector<Contact_GX*>& contacts
    ) const {
        if (node == nullptr) {
            return;
        }

        inorderHelper(node->left, contacts);
        contacts.push_back(node->contact);
        inorderHelper(node->right, contacts);
    }

    void destroyTreeHelper(BSTNode_GX* node) {
        if (node == nullptr) {
            return;
        }

        destroyTreeHelper(node->left);
        destroyTreeHelper(node->right);

        // Delete the BST node, not the shared Contact object.
        delete node;
    }

public:

    BST_GX() {
        root = nullptr;
    }

    // BST owns its tree nodes, but does not own Contact objects.
    ~BST_GX() {
        destroyTree();
    }

    BST_GX(const BST_GX&) = delete;
    BST_GX& operator=(const BST_GX&) = delete;

    bool insert(Contact_GX* contact) {
        if (contact == nullptr) {
            return false;
        }

        return insertNode(root, contact);
    }

    // Returns every contact with this exact full name.
    vector<Contact_GX*> searchName(const string& name) const {
        vector<Contact_GX*> matches;

        searchNameHelper(root, normalizeName(name), matches);

        return matches;
    }

    // The phone distinguishes contacts that have the same name.
    bool deleteNode(const string& name, const string& phone) {
        return deleteNodeHelper(root, normalizeName(name), phone);
    }

    bool deleteNode(Contact_GX* contact) {
        if (contact == nullptr) {
            return false;
        }

        return deleteNode(contact->name, contact->phone);
    }

    // Returns contacts in alphabetical order.
    vector<Contact_GX*> inorderTraversal() const {
        vector<Contact_GX*> contacts;

        inorderHelper(root, contacts);

        return contacts;
    }

    // Deletes all BST nodes without deleting shared Contact objects.
    void destroyTree() {
        destroyTreeHelper(root);
        root = nullptr;
    }

    bool isEmpty() const {
        return root == nullptr;
    }
};


// ==========================================
// 5. PERSON 2: TRIE (PREFIX SEARCH) - BONUS
// ==========================================

class Trie_GX {
private:

    struct TrieNode_GX {
        unordered_map<char, TrieNode_GX*> children;
        vector<Contact_GX*> contacts;

        TrieNode_GX() = default;
    };

    TrieNode_GX* root;

    static string normalizeName(const string& name) {
        string result = name;

        for (char& ch : result) {
            ch = static_cast<char>(
                tolower(static_cast<unsigned char>(ch))
                );
        }

        return result;
    }

    static bool hasChildren(const TrieNode_GX* node) {
        return !node->children.empty();
    }

    void collectMatchesHelper(
        TrieNode_GX* node,
        vector<Contact_GX*>& matches
    ) const {
        if (node == nullptr) {
            return;
        }

        for (Contact_GX* contact : node->contacts) {
            matches.push_back(contact);
        }

        for (auto& entry : node->children) {
            collectMatchesHelper(entry.second, matches);
        }
    }

    // Removes the Contact pointer from the terminal node and prunes
    // nodes that are no longer needed. The Contact itself is not deleted.
    bool deleteNameHelper(
        TrieNode_GX* node,
        const string& normalizedName,
        size_t index,
        Contact_GX* contact
    ) {
        if (node == nullptr) {
            return false;
        }

        if (index == normalizedName.size()) {
            auto it = find(node->contacts.begin(), node->contacts.end(), contact);

            if (it == node->contacts.end()) {
                return false;
            }

            node->contacts.erase(it);
            return true;
        }

        char ch = normalizedName[index];
        auto it = node->children.find(ch);

        if (it == node->children.end()) {
            return false;
        }

        TrieNode_GX* child = it->second;

        bool deleted = deleteNameHelper(
            child,
            normalizedName,
            index + 1,
            contact
        );

        if (deleted && child->contacts.empty() && !hasChildren(child)) {
            delete child;
            node->children.erase(ch);
        }

        return deleted;
    }

    void destroyTrieHelper(TrieNode_GX* node) {
        if (node == nullptr) {
            return;
        }

        for (auto& entry : node->children) {
            destroyTrieHelper(entry.second);
        }

        delete node;
    }

    static void sortMatches(vector<Contact_GX*>& matches) {
        sort(
            matches.begin(),
            matches.end(),
            [](const Contact_GX* first, const Contact_GX* second) {
                string firstName = normalizeName(first->name);
                string secondName = normalizeName(second->name);

                if (firstName != secondName) {
                    return firstName < secondName;
                }

                return first->phone < second->phone;
            }
        );
    }

public:

    Trie_GX() {
        root = new TrieNode_GX();
    }

    ~Trie_GX() {
        destroyTrie();
    }

    Trie_GX(const Trie_GX&) = delete;
    Trie_GX& operator=(const Trie_GX&) = delete;

    bool insertName(Contact_GX* contact) {
        if (contact == nullptr) {
            return false;
        }

        if (root == nullptr) {
            root = new TrieNode_GX();
        }

        string normalizedName = normalizeName(contact->name);
        TrieNode_GX* current = root;

        for (char ch : normalizedName) {
            if (current->children.find(ch) == current->children.end()) {
                current->children[ch] = new TrieNode_GX();
            }

            current = current->children[ch];
        }

        // Avoid inserting the same Contact pointer twice.
        if (find(current->contacts.begin(), current->contacts.end(), contact)
            != current->contacts.end()) {
            return false;
        }

        current->contacts.push_back(contact);
        return true;
    }

    // Returns all contacts whose names begin with the supplied prefix.
    vector<Contact_GX*> searchPrefix(const string& prefix) const {
        vector<Contact_GX*> matches;

        if (root == nullptr) {
            return matches;
        }

        string normalizedPrefix = normalizeName(prefix);
        TrieNode_GX* current = root;

        for (char ch : normalizedPrefix) {
            auto it = current->children.find(ch);

            if (it == current->children.end()) {
                return matches;
            }

            current = it->second;
        }

        collectMatchesHelper(current, matches);
        sortMatches(matches);

        return matches;
    }

    // Public helper, useful when the manager wants to collect results
    // from a Trie node after locating a prefix.
    vector<Contact_GX*> collectMatches(const string& prefix) const {
        return searchPrefix(prefix);
    }

    bool deleteName(Contact_GX* contact) {
        if (contact == nullptr) {
            return false;
        }

        string normalizedName = normalizeName(contact->name);

        return deleteNameHelper(
            root,
            normalizedName,
            0,
            contact
        );
    }

    // Deletes all Trie nodes. The Trie does not own Contact objects.
    void destroyTrie() {
        if (root != nullptr) {
            destroyTrieHelper(root);
            root = nullptr;
        }
    }

    bool isEmpty() const {
        return root == nullptr ||
            (root->children.empty() && root->contacts.empty());
    }
};


// ==========================================
// END OF PERSON 1 + PERSON 2 COMPONENTS
// ==========================================
//
// Integration notes for Person 4:
//
// Add Contact:
//   Contact_GX* c = new Contact_GX(name, phone, email);
//   hash.insertPhone(c);
//   bst.insert(c);
//   trie.insertName(c);
//
// Search by exact name:
//   vector<Contact_GX*> results = bst.searchName(name);
//
// Search by prefix:
//   vector<Contact_GX*> results = trie.searchPrefix(prefix);
//
// Delete Contact (before deleting the Contact object):
//   bst.deleteNode(contact);
//   trie.deleteName(contact);
//   hash.deletePhone(contact->phone);
//   // Person 3 must also remove it from the main doubly linked list.
//   // Only after removing it from EVERY structure:
//   delete contact;
//
// Important ownership rule:
//   The ContactManager should own and delete Contact objects.
//   HashTable, BST, and Trie store non-owning Contact_GX pointers.
//   BST and Trie destructors delete only their own internal nodes.


