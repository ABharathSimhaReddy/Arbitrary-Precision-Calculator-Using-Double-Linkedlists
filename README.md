# Arbitrary-Precision-Calculator-Using-Double-Linkedlists
An Arbitrary Precision Calculator implemented using doubly linked lists to perform high-accuracy arithmetic on integers of unlimited size. Supports addition, subtraction, multiplication, and division by storing each digit as a node, enabling efficient traversal and precise computation beyond standard data type limits.


📖 Project Description :

      The Arbitrary Precision Calculator is a fully custom-built system designed to perform mathematical operations on extremely large integers that go beyond the limits of standard C data types. Since built-in types like int, long long, and even 128-bit integers overflow at high values, this project overcomes that limitation using a doubly linked list (DLL)–based storage structure, enabling calculations on numbers of practically unlimited size.

Each digit of a large number is stored in a separate node of a doubly linked list, making the calculator both flexible and powerful.

🔹 Forward traversal (head to tail) helps with printing numbers and normalization.

🔹 Reverse traversal (tail to head) enables the calculator to process numbers the same way humans perform manual arithmetic.

The calculator supports the four core arithmetic operations:

➤ Addition using precise carry propagation

➤ Subtraction with complete borrow-handling logic

➤ Multiplication implemented as repeated digit-by-digit partial product accumulation

➤ Division based on classical long-division principles

The system follows a modular architecture:

✔️ Input Parsing Layer – Reads and validates strings

✔️ DLL Management Layer – Creates, inserts, deletes, and manages nodes

✔️ Arithmetic Engine – Performs big-number operations

✔️ Output Formatting Layer – Converts results back into readable format

Additional safeguards ensure reliability:

⚠️ Invalid character detection

⚠️ Division-by-zero alerts

⚠️ Empty or malformed input handling

This project closely simulates how high-level languages like Python internally implement big integers, while giving you full control over:

⚙️ Dynamic memory allocation

⚙️ Linked list data structures

⚙️ Algorithmic arithmetic

⚙️ Efficient large-number manipulation

Overall, this calculator demonstrates strong understanding of DSA, memory management, and system-level numerical processing, making it ideal for academic submissions, interviews, and advanced C programming practice.

👨‍💻 Author

Bharath Simha Reddy
