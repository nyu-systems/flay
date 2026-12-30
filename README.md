# Flay
Flay is a control-plane dead code elimination tool for P4 programs. Flay takes a P4 program and control-plane configuration and removes all the code that can not be executed with this particular configuration. Flay also removes code that is dead across programmable blocks. For example, code that is only executed if a header is valid, but that header is never set valid in the parser block.

## Building Flay
Flay is a [P4Tools](https://github.com/p4lang/p4c/tree/main/backends/p4tools) module.
It uses the [`fruffy/flay` branch of P4C](https://github.com/fruffy/p4c/tree/fruffy/flay).
Install the [P4C dependencies](https://github.com/p4lang/p4c#installing-p4c-from-source),
then run these commands from the directory that contains your `flay` checkout.
Skip the clone if you already have that branch checked out in `p4c`.

```sh
git clone -b fruffy/flay https://github.com/fruffy/p4c.git
ln -s "$PWD/flay" p4c/backends/p4tools/modules/flay
cmake -S p4c -B p4c/build -DENABLE_TEST_TOOLS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build p4c/build
ctest --test-dir p4c/build -R '^flay-' --output-on-failure
```

The reference tests use the version of Z3 that P4C builds by default.
Other versions can simplify expressions differently and change which statements Flay removes.

To build the gRPC client and service library, add `-DP4TOOLS_FLAY_WITH_GRPC=ON`
to the CMake command. Building gRPC with the bundled Protobuf requires CMake
3.24 or later. An installed P4Runtime package must include the `grpc` component.

## Comparing controls

`flay_compare` checks whether two compiled controls produce the same outputs
for every input. For example, to compare the ingress controls of two v1model
programs, run:

```sh
cases=flay/targets/bmv2/test/equivalence
p4c/build/backends/p4tools/modules/flay/tools/flay_compare bmv2 v1model Ingress \
    "$cases/source.p4" "$cases/changed.p4"
```

Both controls compute the same egress port. When the ingress port is 8, the
first control writes 8 to `m.port` and the second writes 0. Flay reports
`Different` and prints a counterexample with `arg2.ingress_port = 8`. Arguments
are numbered from zero so that renaming a parameter does not change the result.
Replacing `changed.p4` with `rewrite.p4` gives `Equivalent`.

Flay executes the selected control in isolation. Its inputs can take any value,
including values that the parser never produces. The check covers assignments
and conditionals over booleans and unsigned bit strings, including fields of
structs and headers. For `in` and `inout` headers, Flay treats validity as a
symbolic input and compares fields only when the header is valid. For example,
`header.p4` and `header-rewrite.p4` produce the same outputs because the extra
write in the second control occurs only when the tag is invalid. In contrast,
`header-changed.p4` changes the output when the tag is valid and its ID is 8.

Flay returns `Inconclusive` if it cannot establish that `isValid()` guards a
header field read or if an output still depends on an uninitialized value.
Changes to header validity, header stacks and unions, table applications, and
extern calls are also unsupported. The exit codes are 0 for `Equivalent`,
1 for `Different`, and 2 for an inconclusive check or an error.

The [C++ API](core/interpreter/equivalence.h) separates symbolic execution from
the solver query. `summarizeControl` computes an expression for each `out` and
`inout` field. `checkEquivalence` takes two summaries, a P4C `AbstractSolver`,
and optional assumptions on the inputs. It asks for one input on which any
output defined by the source becomes undefined or changes value. The command
line tool uses Z3.

## Parser analysis

Flay computes data-plane expressions using data-flow analysis with state merging.
These expressions describe the values and reachability conditions at program
points of interest. Data-plane variables remain symbolic, while control-plane
variables serve as placeholders for configuration assignments. Each annotation
captures the paths reaching its program point, allowing specialization queries
to be evaluated independently at that point.

For parsers, Flay first unrolls loops during compilation and then processes the
reachable states in topological order. Before evaluating a state, it combines the
symbolic states from all incoming transitions. Conditional expressions preserve
path-dependent values, and the disjunction of incoming path conditions determines
reachability. This allows a shared destination to be evaluated once without
enumerating every path through the parser. Select transitions preserve first-match
priority, with unmatched inputs taking the default transition or rejecting the
packet. Accept and reject outcomes are combined under the parser's entry
condition. Cycles remaining after unrolling are unsupported.

The resulting expressions are computed once and reused across control-plane
updates. Flay maps each control-plane symbol to the program points it can affect.
An update identifies these points, substitutes the current control-plane
assignments into their expressions, and checks whether specialization must change.
Symbols are matched by structural identity, independently of their IR allocation,
so an update can refer to a symbol already present in the analyzed program.

Flay precomputes Z3 representations to reduce the work required for subsequent
updates. During translation, a traversal-local cache reuses translations of shared
IR nodes. Its pointer keys avoid duplicate translation work; they do not determine
how control-plane symbols match during update processing.

State merging avoids repeated execution of shared parser states, but the resulting
expressions can still be large and costly to simplify. Initial analysis cost must
therefore be measured separately from update-processing cost. The `--skip-parsers`
option omits parser analysis; the paper's initial-analysis measurements in Table 2
use this option.
