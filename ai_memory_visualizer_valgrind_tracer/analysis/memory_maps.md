# AI Memory Visualizer

## 1. Stack Example

### Initial execution

The main function calls walk_stack(0, 3).
Each recursive call creates a separate set of automatic
local variables, typically stored in a stack frame.

### Memory map during recursion

| Stack frame | depth | max_depth | marker |
|-------------|-------|-----------|--------|
| walk_stack  | 3     | 3         | 30     |
| walk_stack  | 2     | 3         | 20     |
| walk_stack  | 1     | 3         | 10     |
| walk_stack  | 0     | 3         | 0      |
| main        | -     | -         | -      |

Each marker is a separate object with its own lifetime.

### dump_frame memory map

During each call to dump_frame:

| depth | local_int | local_buf | p_local |
|-------|-----------|-----------|---------|
| 0     | 100       | "A"       | &local_int |
| 1     | 101       | "B"       | &local_int |
| 2     | 102       | "C"       | &local_int |
| 3     | 103       | "D"       | &local_int |

Stack:

    p_local ---> local_int
    local_buf[16]

The pointer p_local refers to local_int in the current
dump_frame invocation. The first two elements of local_buf
contain a character and a null terminator. The remaining
elements are not initialized.

No explicit heap allocation occurs in this program.

### Object lifetimes

The variables inside dump_frame stop existing when that
function returns.

The marker variable remains alive throughout its corresponding
walk_stack invocation, including during recursive calls.

When recursion unwinds, the walk_stack frames finish in
reverse order:

    depth 3 -> depth 2 -> depth 1 -> depth 0

The entry and exit calls to dump_frame create distinct
local objects, even if their memory addresses are reused.

### Expected execution

The entry depths are 0, 1, 2 and 3.
The exit depths are 3, 2, 1 and 0.

Each marker retains its original value until its function
returns. Exact memory addresses are implementation-dependent.

## 2. Aliasing Example

### Stage 1: Initialization

Stack:

    a = NULL
    b = NULL
    n = 5

Heap:

    No allocated array.

### Stage 2: Heap allocation

The make_numbers function allocates:

    5 * sizeof(int) bytes

The array is initialized using i * 11.

Heap block H:

    Index:  0   1   2   3   4
    Value:  0  11  22  33  44

Inside make_numbers, arr points to H.
The local pointer arr stops existing when the function returns,
but the dynamically allocated array remains alive.

The returned pointer is assigned to a in main.

Stack:

    a ----> H
    b = NULL

### Stage 3: Pointer aliasing

After b = a:

Stack:

    a ----+
          +----> H [0, 11, 22, 33, 44]
    b ----+

Both pointers refer to the same allocation.

No additional memory is allocated by this assignment.

Before deallocation:

    a[2] = 22
    b[2] = 22

The program uses a to manage deallocation.
The pointer b is an alias, not an independent allocation.

### Stage 4: Deallocation

After free(a):

Stack:

    a ----> expired allocation
    b ----> expired allocation

Heap:

    H is no longer a live allocated object.

Both pointer objects still exist in main, but their stored
pointer values become indeterminate.

Calling free(a) does not automatically assign NULL to either
pointer.

### Stage 5: Invalid access

The program subsequently evaluates b in a printf statement.

It then attempts:

    b[2]

This is an invalid read because the array lifetime has ended.

It also attempts:

    b[3] = 1234;

This is an invalid write to freed memory.

Finally, printing b[3] attempts another invalid read.

These operations result in undefined behavior.

The program may appear to work, produce unexpected values,
corrupt memory, or crash. A successful exit does not establish
that the memory accesses were valid.

The allocated array was freed, so the central problem is
use-after-free rather than a missing free operation.

## 3. Critical Review of AI Explanations

AI tool: ChatGPT

### Example 1: Stack frame lifetime

Misleading hypothesis:

All dump_frame local variables remain alive until the
recursive calls finish.

Correction:

dump_frame returns before walk_stack makes its recursive call.
Therefore, its local variables have already reached the end
of their lifetimes. Only the active walk_stack objects persist
during recursion.

### Example 2: Pointer aliasing

Misleading hypothesis:

After free(a), b remains valid because it is a different
pointer variable.

Correction:

The pointer variables are distinct, but both refer to the
same dynamically allocated array. Freeing that allocation
invalidates both aliases.

### Example 3: Freed memory

Misleading hypothesis:

Freed memory always becomes zero and accessing it always
causes a segmentation fault.

Correction:

free does not guarantee that the previous bytes are erased.
Accessing the expired allocation is undefined behavior,
regardless of whether the process crashes.

## 4. References

- https://valgrind.org/docs/manual/manual.html
- https://cmu-sei.github.io/secure-coding-standards/sei-cert-c-coding-standard/rules/memory-management-mem/mem30-c/
- https://github.com/hbtn-edu/ai_memory_visualizer_valgrind_tracer

## 5. Actual Execution Output

### Stack Example

```
stack_example: recursion and stack frames
[enter] depth=0
  &local_int=0x16f4f2f38  p_local=0x16f4f2f38  local_int=100
  local_buf=0x16f4f2f48  local_buf[0]=A
  &marker=0x16f4f2f94  marker=0
[enter] depth=1
  &local_int=0x16f4f2ef8  p_local=0x16f4f2ef8  local_int=101
  local_buf=0x16f4f2f08  local_buf[0]=B
  &marker=0x16f4f2f54  marker=10
[enter] depth=2
  &local_int=0x16f4f2eb8  p_local=0x16f4f2eb8  local_int=102
  local_buf=0x16f4f2ec8  local_buf[0]=C
  &marker=0x16f4f2f14  marker=20
[enter] depth=3
  &local_int=0x16f4f2e78  p_local=0x16f4f2e78  local_int=103
  local_buf=0x16f4f2e88  local_buf[0]=D
  &marker=0x16f4f2ed4  marker=30
[exit] depth=3
  &local_int=0x16f4f2e78  p_local=0x16f4f2e78  local_int=103
  local_buf=0x16f4f2e88  local_buf[0]=D
  &marker=0x16f4f2ed4  marker=30
[exit] depth=2
  &local_int=0x16f4f2eb8  p_local=0x16f4f2eb8  local_int=102
  local_buf=0x16f4f2ec8  local_buf[0]=C
  &marker=0x16f4f2f14  marker=20
[exit] depth=1
  &local_int=0x16f4f2ef8  p_local=0x16f4f2ef8  local_int=101
  local_buf=0x16f4f2f08  local_buf[0]=B
  &marker=0x16f4f2f54  marker=10
[exit] depth=0
  &local_int=0x16f4f2f38  p_local=0x16f4f2f38  local_int=100
  local_buf=0x16f4f2f48  local_buf[0]=A
  &marker=0x16f4f2f94  marker=0
```

### Aliasing Example

```
aliasing_example: aliasing and use-after-free (Valgrind should report it)
  a=0x104779b70 b=0x104779b70 a[2]=22 b[2]=22
  after free(a): b=0x104779b70 (dangling)
  reading b[2]=3
  wrote b[3]=1234
```
