# Valgrind & AI Memory Tracer

## 1. Methodology

The original programs are compiled using the provided
Makefile with debugging symbols enabled.

Valgrind Memcheck is executed using:

    valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./heap_example

    valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./aliasing_example

## 2. Heap Example

### Error: Definitely Lost Memory

Program: heap_example.c

The person_new function creates two separate heap
allocations for each Person:

- A Person structure.
- A dynamically allocated name string.

Before deallocation:

    alice --> Person --> "Alice"
    bob   --> Person --> "Bob"

Bob's name and structure are both correctly freed.

However, person_free_partial(alice) frees only the
Person structure without freeing its name.

After deallocation:

    alice --> expired Person
              "Alice" remains allocated

The pointer stored inside the Person structure is lost
when the structure is freed.

### Expected Valgrind Diagnostic

- Classification: Definitely lost.
- Leaked memory: 6 bytes in 1 block.
- Allocation: malloc(len + 1) in person_new.
- Object: Alice's dynamically allocated name.
- Cause: Lost ownership of a nested heap allocation.

The six bytes contain five characters and the terminating
null character.

The Person structure itself is not leaked because it
was explicitly freed.

This is a memory leak, not a use-after-free error.

No uninitialized memory accesses are expected during
the normal successful allocation path.

## 3. Aliasing Example

The make_numbers function allocates an array containing
five initialized integers.

Before free(a):

    a ----+
          +----> [0, 11, 22, 33, 44]
    b ----+

Both pointers refer to the same heap allocation.

After free(a), the array lifetime ends and neither
pointer can be used to access the expired array.

### Error 1: Invalid Read

Expression:

    b[2]

- Classification: Heap use-after-free.
- Access size: sizeof(int), normally 4 bytes.
- Offset: 2 * sizeof(int), normally 8 bytes.
- Object: The previously freed integer array.

The access attempts to read an integer whose lifetime
has already ended.

### Error 2: Invalid Write

Expression:

    b[3] = 1234;

- Classification: Heap use-after-free.
- Access size: sizeof(int), normally 4 bytes.
- Offset: 3 * sizeof(int), normally 12 bytes.
- Object: The previously freed integer array.

The write targets memory that no longer belongs to
a live allocated object.

This operation may corrupt memory.

### Error 3: Invalid Read

Expression:

    printf("  wrote b[3]=%d\n", b[3]);

- Classification: Heap use-after-free.
- Access size: sizeof(int), normally 4 bytes.
- Offset: 3 * sizeof(int), normally 12 bytes.

The previous invalid write does not restore the
allocation or its lifetime.

Reading the same location remains undefined behavior.

### Expected Heap Summary

The integer array is explicitly freed.

Therefore, no memory leak is expected during the
normal execution path.

The expected errors are two invalid reads and one
invalid write when compiled without optimization
using the provided Makefile.

No uninitialized memory accesses are expected because
all array elements are initialized before use.

Printing a dangling pointer does not itself read
the freed array, although evaluating an indeterminate
pointer value is not portable or guaranteed safe.

## 4. Relationship to Memory Maps

The memory maps distinguish automatic pointer variables
from dynamically allocated objects.

In heap_example, freeing the containing structure does
not automatically free its separately allocated name.

In aliasing_example, freeing the shared allocation
invalidates access through both aliases.

Pointer scope and allocation lifetime are separate
concepts.

## 5. Critical Review of AI Explanations

AI tool: ChatGPT

### Misleading hypothesis 1

Freeing a structure automatically frees all memory
referenced by its pointer members.

### Correction

C does not provide automatic recursive deallocation.

free(p) releases only the allocation identified by p.
The separately allocated name remains allocated.

The correct classification is definitely lost memory
because the only usable reference to the name is lost.

### Misleading hypothesis 2

The invalid accesses are caused by uninitialized
array elements.

### Correction

Every array element is initialized by make_numbers.

The actual problem is that free(a) ends the lifetime
of the shared heap allocation before b is dereferenced.

These are use-after-free errors, not uninitialized
memory errors.

### Misleading hypothesis 3

Setting a to NULL would also make b safe.

### Correction

a and b are independent pointer variables containing
references to the same allocation.

Assigning NULL to a does not modify b or restore
the lifetime of the freed allocation.

## 6. Conclusion

heap_example demonstrates a memory leak caused by
lost ownership of a nested heap allocation.

aliasing_example demonstrates invalid reads and writes
caused by accessing an expired heap allocation through
a dangling alias.

Successful program termination does not prove that
memory operations were valid.

## 7. References

- https://valgrind.org/docs/manual/manual.html
- https://cmu-sei.github.io/secure-coding-standards/sei-cert-c-coding-standard/rules/memory-management-mem/mem30-c/
- https://github.com/hbtn-edu/ai_memory_visualizer_valgrind_tracer
