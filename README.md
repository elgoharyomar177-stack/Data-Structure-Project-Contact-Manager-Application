# Contact Manager Application — Data Structures (`_GX`)

A C++ contact management backend built around multiple synchronized data structures to provide $O(1)$ phone lookups, alphabetical ordering, prefix autocomplete, and action undo history.

---

## Architecture & Memory Ownership

* **Single Source of Truth:** Every contact is instantiated once on the heap as a `Contact_GX` object.
* **Non-Owning Indexes:** `HashTable_GX`, `BST_GX`, and `Trie_GX` store non-owning pointers (`Contact_GX*`) to those objects. Destroying or clearing an index only frees its internal nodes/entries—never the underlying `Contact_GX` instances.
* **Manager Responsibility:** The integrating manager (e.g., `ContactManager`) is responsible for allocating `Contact_GX` objects and deleting them **only after** removing their pointers from every active data structure.

---

## Component Breakdown

### 1. `Contact_GX` (Data Model & Doubly Linked List Node)
Represents a single contact record and acts as a node for a doubly linked list.

* **Fields:**
  * `name`, `phone`, `email` (`std::string`): Contact details.
  * `prev`, `next` (`Contact_GX*`): Pointers to adjacent nodes in the main doubly linked list (initialized to `nullptr`).
* **Constructor:**
  * `Contact_GX(string n, string p, string e)`: Initializes contact fields and sets list pointers to `nullptr`.

---

### 2. `HashTable_GX` (Phone Number Index)
Wraps `std::unordered_map<string, Contact_GX*>` to enforce unique phone numbers and provide average $O(1)$ lookup, insertion, and deletion by phone.

* `bool phoneExists(const string& phone)`: Checks whether a phone number is already registered.
* `bool insertPhone(Contact_GX* contact)`: Indexes a contact by `contact->phone`. Rejects `nullptr` or duplicate phone numbers.
* `Contact_GX* searchPhone(const string& phone)`: Returns the matching `Contact_GX*`, or `nullptr` if not found.
* `bool deletePhone(const string& phone)`: Removes a phone entry from the hash table.
* `bool updatePhone(const string& oldPhone, const string& newPhone)`: Re-keys an existing contact to `newPhone` (verifying `newPhone` is not already taken) and updates `contact->phone`.
* `int size() const` / `bool isEmpty() const` / `void clear()`: Utility methods for inspecting and resetting the index.

---

### 3. `UndoStack_GX` (Action History)
Uses `std::stack<Action_GX>` (LIFO) to track reversible mutations (`ADD` and `DELETE`) so the manager can roll back recent changes.

* **`ActionType_GX` (Enum):** Defines supported undoable operations (`ADD`, `DELETE`).
* **`Action_GX` (Struct):** Stores the `type` along with a snapshot of the contact's `name`, `phone`, and `email` so deleted contacts can be reconstructed.
* **Methods:**
  * `void pushAction(const Action_GX& action)`: Pushes a pre-built action onto the stack.
  * `void pushAdd(const string& name, const string& phone, const string& email)`: Records an addition event.
  * `void pushDelete(const string& name, const string& phone, const string& email)`: Records a deletion event.
  * `bool popAction(Action_GX& action)`: Pops the most recent action into `action`; returns `false` if the stack is empty.
  * `bool isEmpty() const` / `int size() const` / `void clear()`: Stack inspection and reset utilities.

---

### 4. `BST_GX` (Binary Search Tree — Exact Name Search & Sorting)
Organizes contacts alphabetically for ordered traversal and exact full-name lookups.

* **Ordering & Tie-Breaking:** Names are normalized to lowercase (`normalizeName`) for case-insensitive comparisons. If two contacts share the exact same name, `comesBefore` breaks ties using `phone` (`first->phone < second->phone`).
* **Copy Prevention:** Copy constructor and copy assignment are deleted (`= delete`) to prevent shallow-copy double-frees of tree nodes.
* **Methods:**
  * `bool insert(Contact_GX* contact)`: Inserts a contact pointer into its sorted position.
  * `vector<Contact_GX*> searchName(const string& name) const`: Returns all contacts whose normalized full name matches `name`.
  * `bool deleteNode(const string& name, const string& phone)` / `bool deleteNode(Contact_GX* contact)`: Removes the specific node matching both name and phone (handling 0, 1, and 2 children via in-order successor replacement).
  * `vector<Contact_GX*> inorderTraversal() const`: Returns all contacts sorted alphabetically (and by phone for duplicate names).
  * `void destroyTree()` / `bool isEmpty() const`: Frees all `BSTNode_GX` nodes without deleting `Contact_GX` objects.

---

### 5. `Trie_GX` (Prefix Tree — Autocomplete Search)
Indexes contact names character-by-character (case-insensitive) to support fast prefix lookups.

* **Node Structure (`TrieNode_GX`):** Stores a map of child characters (`unordered_map<char, TrieNode_GX*>`) and a `vector<Contact_GX*>` at terminal nodes to support multiple contacts sharing the same full name.
* **Methods:**
  * `bool insertName(Contact_GX* contact)`: Traverses/creates nodes for each character of the normalized name and appends `contact` at the terminal node (preventing duplicate pointers).
  * `vector<Contact_GX*> searchPrefix(const string& prefix) const`: Navigates to the end of `prefix`, collects all descendant contacts, and returns them sorted alphabetically (with phone tie-breaking).
  * `vector<Contact_GX*> collectMatches(const string& prefix) const`: Public alias for `searchPrefix`.
  * `bool deleteName(Contact_GX* contact)`: Removes `contact` from its terminal node and recursively prunes any orphaned nodes that have no remaining contacts or children.
  * `void destroyTrie()` / `bool isEmpty() const`: Frees all `TrieNode_GX` memory without deleting `Contact_GX` objects.

---

## Synchronization Workflow (Integration Guide)

| Operation | Execution Order |
| :--- | :--- |
| **Add Contact** | 1. Allocate `Contact_GX* c = new Contact_GX(...)`<br>2. Insert into `HashTable_GX`, `BST_GX`, `Trie_GX`, and the Doubly Linked List<br>3. Push `ADD` onto `UndoStack_GX` |
| **Search** | • **By Phone:** `hash.searchPhone(phone)`<br>• **By Exact Name:** `bst.searchName(name)`<br>• **By Prefix:** `trie.searchPrefix(prefix)`<br>• **Sorted List:** `bst.inorderTraversal()` |
| **Delete Contact** | 1. Push `DELETE` snapshot onto `UndoStack_GX`<br>2. Remove pointer from `BST_GX`, `Trie_GX`, `HashTable_GX`, and Doubly Linked List<br>3. Call `delete contact` only after all structures are updated[cite: 1] |

```
