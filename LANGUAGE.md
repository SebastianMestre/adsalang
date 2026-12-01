
# Goals / Ideas

record types

type system is bidirectional, full type hints in function declarations

garbage collected -- would like to have some opt-out in some way, that lets you
do manual memory mgmt, but think about this later

function arguments deep-copied by default -- write `ref` for (const) references,
write `mut ref` for mutable references

if access access a record `ref`, you get a `ref`
if access access a record `mut ref`, you get a `mut ref`
if access access a local record value, you get a `mut ref`.

you can pass `mut ref` to a function expecting `ref` (`T mut ref <: T ref`)
you can pass mutable values to a function expecting `ref` or `mut ref` (`T mut <: T mut ref`)

^ well idk i need to more thoroughly understand the difference between `T` and
`T ref` -- maybe like C++ we can just say all expressions with a `T` actually
have type `T ref`, and it's only when it appears in a "left side" position that
it makes a difference? i guess there is some difference between the type of
value at some place in memory, which is actually `T` or `T ref`, but expressions
don't need to care?

you declare using `let` and its not mut -- you need `let mut` for that.

parametric polymorpism

```
fn id[T](x: T): T => x
```

there are anonymous functions and they are closures

```
fn map[T, U](l: array[T], f: (U)->T): array[U] {
	...
}

fn incrAll(l: array[int]) => map(l, |x: int| x+1);
```

type declarations say `type`

```
let Items = array[Item];
```

the language has arrays, with the common brace notation, and it has some notion
of iteration (maybe hardcoded to arrays and ranges for now)

```
let mut a = [1, 2, 3];
n = len(a)
for (i in 0..n-1) {
	a[i] = a[i] + 1;
}
for (x in a) {
	print(x);
}
```

there could be some issue with braces meaning array access in expressions and
type application in types, but hopefully the places in the syntax where each can
appear is disjoint (this is an explicit goal actually)

`int` = 64-bit signed 2s-complement integer (i.e. `int64_t` in C++)

## Abstract Syntax

```
types

t ::= x               [ty-var]
    | x[t,...]        [ty-app]
	| (t,...) -> t    [ty-fun]
	| { x:t,... }     [ty-record]

expressions

e ::= x                    [var]
    | n                    [int lit]
	| e(e,...)             [app]
	| |x:t,...| e          [lam]
	| e + e                [binop +]
	| e - e                [binop -]
	| e[e]                 [index]
	| e.x                  [field]
	| if t then t else t   [ifte]
	| imp { s;... }        [imperative]

global declarations

g ::= fun-decl
    | type-decl

fun-decl ::= 'fn' x type-params (x:t, ...) : t fun-body
type-params ::= '' | [x,...]
fun-body ::= { s; ... } | => e;

type-decl := 'type' x = t;

program ::= g...

statements

s ::= e | 'for' ... (TODO) | 'if' (TODO)
```


## Typing rules

TODO

