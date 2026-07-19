# Fun Facts
In C/C++, there is a design principle called "declaration reflects use" and it means just that: the way you declare variables/functions is similar to way they're used.

```cpp
// Declaration with array index operator
int[] x;
/// Use with array index operator
x[0]
```

```cpp
// Declaration with the dereference pointer operator
int *x;
/// Use with the dereference pointer operator
*x
```

```cpp
// Declaration with parentheses and a parameter list
int doSomething(int x);
/// Use with parentheses and a parameter list
doSomething(5);
```

# Variables
Variables are a way to store values and referenced by their identifier.
## Declaration vs Initializing
Declaration refers to creating a variable/function. Initializing is when you declare a variable AND give it an initial value. Initializing is good practice since it forces the variable to have a known state/value before using it. Without initializing, the value can be anything that was stored in that memory location before it became your variable which can have unintended side effects.

```<type> <identifier> [= value];```

```cpp
int myVariable; // declaration
char myOtherVariable = 'c'; // declaration with initialization
```

## Primitive Types
Built in data types are called "primitives" (as opposed to user-defined types).

```int``` is a 32-bit signed integer (-2,147,483,648 to 2,147,483,647)  
```short``` is a 16-bit signed integer (-32768 to 32767)  
```long``` is either a 32-bit (windows) or an 64-bit(linux/mac) signed integer  

```cpp
int x = 123;
short int si = 200; 
long int li = 5000L; // you have to put an l or L at the end to denote a Long type.
// you can shorten the syntax and remove the 'int' from shorts/longs.
short s = 1;
long l = 1L;
// because 'long' is a modifier though, there is also the long long
long long ll = 4000L; // this is guaranteed to be at least 64-bit (unlike long int which is either 32-bit or 64-bit depending on the machine)
```

By default, non-decimal numbers are treated as ints unless you specify otherwise. short and long are technically "modifiers", so the true syntax to create them are ```short int x = 0;``` 

```float``` is a 32-bit floating point type (it can have decimals).  
```double``` is a 64-bit floating point type

```cpp
double d = 0.124; // Decimals by default are doubles
float x = 3.4f; // Unless specified to be a float with an f
long double ld = 3.4; // This technically exists but I've never seen it ever used.
```

```bool``` store a true/false value. Nothing really special here. C didn't have bool natively (it was a library) but C++ does. In C, you would use numbers. 0 was false, anything else was true.

```cpp
bool b = true;
bool b2 = false;
```

```char``` is technically a number under the hood and it's size is the smallest needed to store character information. This is usually 8-bits.
```cpp
char c = 'c'; // characters can be represented by single quotes
char A = 65; // or as the number representation in ASCII (65 is capital A)

'A' == 65; // because char are numbers, this will evaluate to true. Good thing to keep in mind.
```

There are also modifiers you can use with integer types to specifiy whether negative numbers are allowed. This can be good for representing values that cannot be negative (like real-world length/sizes) but it can also give you more positive values to work with (since you aren't splitting it with the negatives).

```signed``` is the default for integer values and it splits the range of possible values into possible/negative. It actually does this by using the first bit for the sign and the rest for the value. So in a 32-bit number, you have 1-bit for the sign and 31-bits for the value (31-bits is half of 32-bits).
```unsigned``` only allows positive values, using all 32 bits for the value. (0 to 4,294,967,295)

```cpp
unsigned int x = 3147483647; // bigger than the signed int max value of 2,147,483,647
signed int y = -3000; // unsigned cannot represent negatives, but signed can. Again a normal 'int' is signed by default, but this is a good way to indicate that it's supposed to be.
```

## Fixed-width types
Because primitives can hold different values on different machines, you can use fixed-width types to be consistent if needed. These belong to the ```stdint``` library.

```size_t``` is guaranteed to be able to store whatever the maximum size of array/memory your machine can handle. That makes it best for storing the size of an array/vector/etc. and you'll see it in the function definitions for these types. It can be implicitly/explicity converted to an ```int``` if needed, but if you're somehow using an array with more elements than an ```int``` can handle, it will overflow.

```cpp
std::vector v;
size_t vectorSize = v.size();
```

These next set are guaranteed to be a certain size and only use the exact size they need. These are useful for saving memory when you know you only need a certain size, but also for guaranteeing that the machine you're running on will allocate the right amount. Remember, ```int```, ```long```, ```short``` can change depending on the machine you're running on.

```int8_t, int16_t, int32_t``` are signed ints with a fixed size of 8-bits, 16-bits, 32-bits, respectively.  
```uint8_t, uint16_t, uint32_t``` are the unsigned equivalents.

```cpp
uint32_t color = 0xFFFFFFFF; // hex color codes are a good use case for these, since they're 32-bits always.
```

## Pointers
### Addresses
In languages like Java, the hardware you're running on is abstracted away and you almost never have to think about it. Storing variables, creating arrays, etc doesn't require you to know anything about what "storing" data on a machine looks like or even means. The Java Virtual Machine (JVM) will handle it.  

In C/C++, there is no garbage collector picking up after you. You need to know a little about what memory is, how it's used, and how to take care of it yourself.  

In your computer, you have a hard drive or RAM or a CPU with cache memory, but it all boils down to a big series of bytes. And each byte has an ```address``` that describes its location. The first byte is address 0, the next is 1, then 2, and so on. Because machines have many many bytes, addresses are usually represented by hexadecimal, since you can store more information in less space than decimal and it converts really well between binary (which is actually how computers represent stored information).

```
Address | Value
0x0000  | 0
0x0001  | 0
0x0002  | 0
...     | ...
0xFFFF  | 0
```

In C, you can store memory addresses with ```pointers```. You can also convert between the memory address and the value stored at that address with the pointer dereference operator ```*``` and the address-of operator ```&```.

```cpp
int x = 42; // this is a normal int, stored somewhere in memory.

int *x_ptr = &x; // this is a 'pointer' to an int (declared using the int* notation) initialized with the address of x (using the & operator).

std::cout << x_ptr << " | " << x; // 0x2a45 | 42

// De-referencing the pointer to get at its value (again, using the * operator. Declaration reflects use)
std::cout << x_ptr << " | " << *x_ptr; // 0x2a45 | 42

// You can change the value under the pointer and since 'x' is the underlying value, it also changes.
*x_ptr = 69;

std::cout << x; // 69 (the underlying value was changed)

```

When using the ```&x``` expression, this actually returns the address of the FIRST byte that represents ```x```. Remember ```x``` is a 4-byte integer and each byte has its own address.  

Below shows a section of memory, the first row are the addresses, the second row is the value stored in each byte, the third row shows the chunk that represents ```x```. Here the value 0x00000045 (stored in x's 4 bytes is the decimal value 69)
```
                     | x_ptr|
|0x2a42|0x2a43|0x2a44|0x2a45|0x2a46|0x2a47|0x2a48|0x2a49|
| 0x00 | 0x00 | 0x00 | 0x00 | 0x00 | 0x00 | 0x45 | 0x00 |
                     |             x             |
```

### Endian-ness
The diagram above is actually inaccurate on any modern machine. Intel/AMD store the number backwards, with the least-significate byte first. This is called ```little endian```. Storing the most-significant byte first is ```big endian```.

```
                     | x_ptr|
|0x2a42|0x2a43|0x2a44|0x2a45|0x2a46|0x2a47|0x2a48|0x2a49|
| 0x00 | 0x00 | 0x00 | 0x45 | 0x00 | 0x00 | 0x00 | 0x00 |
                     |             x             |
```

Endian-ness comes from a story where two groups of people take sides over the best way to orient a soft-boiled egg when cracking the end to eat it. One group puts the little end up (the little endians) and the other puts the big end up (the big endians). For some reason the founders of computer architecture decided to reference that.

Big Endian is the human-readable way to represent numbers (0x0045) and has some benefits (because the sign of a signed integer is the first bit, big-endian systems can determine that faster), but Little Endian has more. Arithmetic (which is basically all computers do) is performed right-to-left (add ones, then tens, etc). This means reading right-to-left is more memory efficient, as you dont need to read the higher bytes until you're ready to use them. It also makes casting easier. If you have 0x00000045 and want to cast it to the smaller 0x0045, on a Big Endian system, the first byte of the number moves, so you need to update the pointer references. On a Little Endian system, it doesn't. The pointer is always pointing to the part kept when casting.

### Arrays
Variables are great for storing one value, but Arrays are for storing multiple values.  
Arrays are statically allocated, meaning you need to know their size when created and that size cannot change. The benefit here is that all elements of the array are sequential in memory, guaranteed. The first element is at address 1, the next one at 2, and so on.

C offers the array index operator ```[]``` for declaring and accessing arrays.
```cpp
int arr[8]; // this is an array of integers with 8 elements
int arr[] = {1, 2, 3, 4, 5, 6, 7, 8}; // this is an initialized array with 8 elements 

// Printing an uninitialized array of 8 ints btw. The elements are whatever was left there by the last tenants
// 4199968, 2008113342, 0, 1, 72, 1972380, 6422376, 4200075

// Arrays are indexed using the same operator (declaration reflects use)
std::cout << arr[0];
```

The array index operator ```[]``` is something called ```syntactic sugar``` if you're into vocab. It's a shortcut for what's actually going on under the hood.  

If you think about an array, keeping track of where every element is would take a lot of space. One integer is 4-bytes, so an array of 8 bytes must be 32-bytes long. But if you know that every element of an array is sequential in memory, then you only need to know where the first element is and how many elements there are to keep track of. That's 4-bytes for a pointer to the first element, and maybe 4 or 8-bytes for the size, for a total of 8-12 bytes.

```cpp
int* arr;
size_t size = 8;
```

To find a particular element, you can start at the first element can skip 4-bytes (the size of an int) at a time down to the index of the element you want. This is why the index of the first element is 0. You don't need to skip anywhere to get to it.

```cpp
// this is what the [] operator does under the hood. arr[4] is the equivalent expression here.
int elementAt4 = *(arr + sizeof(int) * 4); // sizeof(type) returns the size in bytes of the provided type.

int elementAt2 = arr[2]; // you can actually still use the array index operator on a pointer to treat it like an array. This will get whatever is 2 "integer-spaces" away from the arr pointer.
```

### Memory Allocation
There is a glaring piece missing from the above array implementation, and that is how does the program *know* that the arr pointer needs 8 elements (represented by the size variable). Well it doesnt. You have to allocate that memory for it.

The ```memory``` library has the ```malloc``` and ```free``` functions for this.

Malloc (memory allocation) takes a size (in bytes), finds a free spot that's big enough, and returns the address of where it found them.  
```void * malloc(size_t size);```

```cpp
int* arr = NULL; // pointers have a default initializer of NULL to prevent you from accidentally referencing a location you don't mean to (NULL is basically address 0, which the OS wont let you access)
size_t size = 8;

// remember the size of the memory you need is not the number of elements, but the number of bytes they all take up. 
arr = (int*)malloc(sizeof(int) * size); // malloc doesn't know you want integers, so you have to cast the returned pointer to the type you need.

std::cout << arr[5]; // you can now use arr like any array
```

Now that you've told the OS that you want 32-bytes and assigned them to the ```arr``` identifier, the OS will not re-allocate those bytes to anyone else until you specifically tell the OS that it can. That memory is reserved until you ```free``` it. In Java, there is a garbage collector that keeps track of memory and will see when allocated memory isn't needed anymore and free it up. In C, you are that garbage collector.

```void free(void *);```

```cpp
free(arr); // when you're done with the arr, you can free it. The OS can now reuse this block of memory
arr = NULL; // it's a good idea to zero-out pointers after use, again to prevent unintended accessing after it's been freed
```

Forgetting to free allocated memory creates a ```memory leak```. Where you keep allocating, but not freeing any memory, so your programs eats more and more until your machine runs out and your program crashes. On a dumber machine, the entire OS would crash (the fated Blue Screen of Death), but these days the OS will notice and kill the process before it causes issues.

If you malloc, you must free. They come in pairs.

So why use malloc at all? If the [] seems easier? Arrays allocated with [] are allocated on the Stack, which is a smaller chunk of memory that's managed by the CPU. The CPU knows when the array is out of scope and will push the array out of the stack when it thinks it's done with it. This is fine for small arrays meant for local use, but the stack is limited memory (if it filled up, you get the famous Stack Overflow error) and you don't control when it's freed up, which can be useful.

Using malloc allocates the array on the Heap, which is basically your RAM. There's more space and you are in control of how long that memory stays allocated for (for better or worse).

It is possible for ```malloc``` to fail to find enough memory, to which it will return a ```NULL``` pointer. Best practice is to check for that, just in case.

```cpp
arr = (int*)malloc(sizeof(int) * size);
if (arr == NULL) {
    // print err
}
```

### Strings
If we have characters, and we have arrays, then we have strings of characters (or just strings). Other languages build-in the string type, but not C (C++ has the string library). If you want em, you gotta build em.

C does have the string literal (the ```"```) but to store it, you have to use a character array

```cpp
char[] string = "Hello";
char* alsoAString = "Hello World";
```

What if you want an array of strings? If an array is a pointer, and a string is an array of char, is an array of strings a... pointer to a pointer to a char? Yes.

```cpp
char** myStrings;
size_t sizeOfStrings = 8;
size_t sizeOfArray = 2;

// allocate an array of pointers, each will point to one of your strings
myStrings = (char**)malloc(sizeof(char*) * sizeOfArray);

// iterate over each string and allocate them all, storing pointer to each
for (int i = 0; i < sizeOfArray; i++) {
    myStrings[i] = (char*)malloc(sizeof(char) * sizeOfStrings);
}

myStrings[0] = "Hello";
myStrings[1] = "World";

std::cout << myStrings[0] << " " << myStrings[1];
```

You can also just use the ```std::string``` type, which encapsulates all of this logic under the hood. Still, it's good to know HOW these libraries work and it makes you a smarter/better developer when you understand them.

# Functions

# Structs/Classes

## Encapsulation

# Pass by Reference/Value

# First Class
## Function Pointers

# Inheritance

# Polymorphism

# Virtual Functions

# Abstract Functions

# Interfaces

# Operator Overloading

# Unions

# Standard Library and Other Useful Stuff

## stdint, stdio, stdlib

## iostream

## array, vector, queue
## string