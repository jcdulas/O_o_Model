# Architecture

A guide for a developer who joins the project: where things are, how they fit, and where to start reading.

## Model and solver boundary

In JavaScript, Model and Solver are separate WASM modules. In Python, `oo_model` and
`oo_solver` run in one CPython process. `model_from_reader(deck)` imports Arrow buffers
through release callbacks, and result arrays retain their native owner. The diagram below
shows the WebAssembly transport.

![Two independent module memories exchange model table packages and result arrays through JavaScript.](images/reader-solver-boundary.svg)

*Model exposes model queries and in-memory results. File adapters handle persistence. Solver owns the finite element calculations.*

The application loads each module independently. A query table becomes a byte package through `toPackage()`;
the receiving module imports that package and checks its data contract. A C++ pointer stays in the memory that owns
it. The [table-package guide](table-package.md) describes the transport and retained ownership.

The solver returns result arrays. The application may explicitly add them to the reader's `MemoryResults`, attach
them to a model and use the same query and export APIs as for file-backed results. The
[solver architecture guide](https://jcdulas.github.io/O_o_Solver/docs/architecture.html) follows the calculation side.

## File adapters

Applications can build and query a deck with `oor::core`. This CMake target has no dependency on the file
adapters. The standard `oor::api` facade links the configured adapters and preserves content-based detection for
`readModel`. The names and versions of the stored formats are independent of the solver's table contract.

| CMake target | Public API | Responsibility |
| --- | --- | --- |
| `oor::core` | `oor/api/CardEdits.hpp`, `oor/api/ControlEdits.hpp`, `oor/api/Queries.hpp` | In-memory decks, defaults, references, controls, results and queries |
| `oor::oos` | `oor/formats/oos.hpp` | Read text and includes, write text, report omitted data |
| `oor::ooh5` | `oor/formats/ooh5.hpp`, `oor/results/archive/ArchiveWriter.hpp` | Read and write typed HDF5 archives, embedded models and result tables |
| `oor::xlsx` | `oor/results/xlsx/XlsxWriter.hpp` | Export a result workbook |

The adapters live in [O_o_OOS](https://github.com/jcdulas/O_o_OOS) and [O_o_OOH5](https://github.com/jcdulas/O_o_OOH5).
Model fetches the selected revisions during CMake configuration. To use existing checkouts offline, set
`FETCHCONTENT_SOURCE_DIR_OOR_OOS` and `FETCHCONTENT_SOURCE_DIR_OOR_OOH5` to their absolute paths.
The memory-only build skips both downloads.

The default value of the CMake cache entry `OOR_FORMATS` is `oos;ooh5;xlsx`. To build just the core in a
parent CMake project, configure with `-DOOR_FORMATS=`, use `add_subdirectory` for the Model and link
`oor::core`. Use `-DOOR_FORMATS=oos` for a text-only distribution. HDF5 is discovered only for `ooh5`.
Format selection applies at build time to both language interfaces.
With native tests enabled, `ctest --test-dir <build> -R "^reader[.]"` exercises the core and each selected model adapter
as independently linked executables.

**JavaScript / WebAssembly** — with an active Emscripten SDK:

~~~sh
emcmake cmake -S . -B build/wasm-memory -DOOR_FORMATS= -DOOR_BUILD_TESTS=OFF -DOOR_BUILD_WASM=ON
cmake --build build/wasm-memory --target oor_reader_package
~~~

**Python / native C++** — from a checkout with the native toolchain:

~~~sh
python -m pip wheel . --no-deps -Ccmake.define.OOR_FORMATS= -Cbuild-dir=build/python-memory -w build/wheels-memory
~~~

Both builds expose the [model construction API](model-construction.md). The compatibility facade reports an error
when an application requests a file operation whose adapter was omitted. Standard distributions include all adapters.

## The modules

The table below describes the source directories. The CMake targets above assemble the file-specific
implementations from these directories. The layering check keeps public includes pointing toward lower levels.

| Module | Namespace | What it does | Start reading at |
| --- | --- | --- | --- |
| `base` | `oor::base` | diagnostics, errors, IDs, number parsing and formatting, small math, a thread pool | `diagnostics/Diagnostic.hpp` |
| `io` | `oor::io` | binary data and memory-mapped files | `files/MappedFile.hpp` |
| `deck` | `oor::deck` | model records, comments, Include files, source metadata and staged file writes | `records/ModelText.hpp` |
| `model` | `oor::model` | the model: one typed table per card type (column storage), control sections and typed card records | `core/Model.hpp`, `core/CardRecord.hpp` |
| `results` | `oor::results` | in-memory and lazy result tables, result catalogue and workbook export | `core/ResultTable.hpp` |
| `analysis` | `oor::analysis` | geometry, coordinate frames, mass, sections, laminates, mesh quality, adjacency, components, validation checks | `geometry/ElementGeometry.hpp` |
| `query` | `oor::query` | the query engine (plans, columns, expressions), named queries and CSV export | `named/NamedQueryRegistry.hpp` |
| `api` | `oor::api` | the simple entry points used by the WebAssembly module: `Deck`, `Results`, `runQuery` | `Deck.hpp`, `Results.hpp`, `Queries.hpp` |

The WebAssembly module (`wasm/src/Bindings.cpp`) only converts JavaScript values to the types of `oor::api` and back.

![The reader dependency chain api, query, analysis, results, model, deck, io and base, with a direct results-to-io archive dependency.](images/reader-layers.svg)

*Arrows point to directly required libraries. The extra storage link lets result readers and writers use `io`.*

## How a model is read

![Text input passes through the lexer and ModelFileReader; native archive columns pass through ArchiveModel. Both construct typed model tables used by analysis and model/result queries.](images/reader-model-query.svg)

*Text records and native archive columns populate the same model. Model analysis derives quantities for queries.*

A model file (`.oos`, [model-format.md](model-format.md)) writes a card as one record in a compact order. The card
layout catalogue (`formats/oos-layouts.json`, compiled into the library) maps each record field to the internal slots
used by its typed card reader. `model::ModelFileWriter` turns the slots a card writer fills back into a record. These
slots are described in the layout catalogue; public card APIs use the compact record order and exact neutral names.
The native archive freezes their meaning as a versioned binary model schema and includes the catalogue for independent
readers. A change to that binary slot contract requires a new model schema version.

The catalogue is generated by `tools/oos_layouts/` and listed card by card in
[model-format-cards.md](model-format-cards.md). Each card type has a folder `src/model/cards/<family>/<card>/` with its
table and a card struct in `include/oor/model/cards/<family>/<card>/`. The registry is `src/model/cards/AllCards.cpp`.

`api::Deck::readModel` also recognizes `.ooh5` archives by content. The archive model reader lives in `results/archive`
so the `model` module remains independent of archive storage. It rebuilds the same card tables through `FieldReader`
using typed fields, avoiding numeric text conversion. The archive lists result tables without loading the model;
`Results::model()` loads and attaches it on demand. See [the archive specification](archive-format.md#native-model).

## How results are read

![A model/results archive opens its result indexes first. Result values load by selection; model() independently loads and attaches the optional model. File-backed and memory results share table APIs.](images/reader-results.svg)

*Metadata selection precedes value loading. The result catalogue supplies the component layouts shared by the input
paths and writers.*

- **`ResultCatalogue`** (`results/core/ResultCatalogue.hpp`, data in `ResultCatalogueData.cpp`) says which components a
  table of each kind and element type has. Every reader, writer and table made in memory uses it, so a ShellQuad4 stress
  table has the same columns whatever file it came from.
- **The archive** (O_o_OOH5, `src/results/archive/`): `ArchiveWriter.cpp` writes tables as they are pushed (a session), then the
  index; `ArchiveModel.cpp` writes optional native model columns at session creation. `ArchiveResultFile.cpp` reads the
  result index at once and table values step by step, when asked. The facade's `Results::model()` loads and attaches
  the embedded model separately and caches its deck. Writes include the attached model, or preserve the embedded one
  before it has been loaded. The format is described in [archive-format.md](archive-format.md).
- **The Excel workbook** (`results/xlsx/XlsxWriter.cpp`, an output only): an index sheet with links, one sheet per
  table (a line per step and row, a column per component), split past Excel's row limit. The ZIP container is
  `io/zip/Zip.cpp` (zlib); the XML of the sheets is written by hand, with no third-party library.
- **Tables made in memory** (`results/core/MemoryResults.hpp`): how a program hands results to the library.

## Model construction and editing

The [construction API](model-construction.md) has three responsibilities. The JavaScript adapter in
`wasm/js/model-editing.js` maps named objects through the cached compiled card catalogue and offers lightweight
case-section handles. `wasm/src/ModelEditingBindings.cpp` converts objects and typed arrays, returning owned snapshots.
`api/CardEdits` and `api/ControlEdits` validate batches and edit the existing native model structures. C++ tests exercise
that domain logic independently of JavaScript.

Fixed-layout card batches enter typed field readers without decimal conversion. Identifier indexes and column
capacity are reserved by batch. All card rows are validated before IDs are registered; failed temporary rows remain
invisible tombstones. A successful replacement calls the table's `store` function, retaining the original key and row,
and tombstones its temporary input row. It does not rebuild the rest of the table. Explicit compaction reclaims dead
rows while retaining keys. Copy-on-write buffers remain snapshots when a model or query shares them.

Case edits use the same command catalogue, value checks and inheritance rules as model input. Card data and control
data have independent revision counters. Full control replacement assigns fresh keys; small edits retain section
identity. Part decks alias the owning root's shared pointer, keeping their models alive without raw JS pointers.

## How a query runs

A named query (`src/query/named/<family>/<query>.cpp`, one class each) receives the model, the result sets and its
arguments (`QueryRun`), and returns a `QueryTable` (columns that share their buffers). The columns of the cards
("id", "xyz" of a Node) come from the `StoredColumnCatalogue`, filled once by `src/query/providers/columns/` (one file
per family of cards).

Stored columns and computed quantities feed the same table interface. Buffers can be shared within the reader.
Exporting a table package is the explicit transport step to an independently loaded module; it preserves the column
layout and metadata rather than exposing the reader's memory.

## Conventions

- C++20, the subset GCC 12 supports; `-Wall -Wextra -Wpedantic -Werror` natively.
- Names: types and enum values `CamelCase`, functions and variables `camelCase`, members `m_name`, constants
  `UPPER_CASE` (`.clang-format`: 4 spaces, 120 columns, braces on their own line).
- Errors are exceptions (`base/errors/Errors.hpp`): `IoError` (a file cannot be read), `DeckError` (a model is wrong, in
  strict mode), `UsageError` (a caller gave something that makes no sense), `EmptySelectionError`, `QueryError`.
  Problems that do not stop the work are diagnostics, kept with what they are about.
- Everything is written in English. Comments say *why*; the code says *what*.
- WebAssembly: 64-bit (Memory64) and one thread; the thread pool has zero workers there and runs everything on the
  calling thread.
- Natively, the calls of `runQuery` share worker threads that are never destroyed: a pool destroyed at the end of the
  process would wait for workers the system has already ended when the library is inside a shared library on Windows.
  A host that unloads the library earlier gives its own pool to `runQueryWithPool`, as the Python extension does.

## Tests

- `tests/cpp/<module>/`: one Catch2 executable per module; each test case is a ctest test. They run natively only.
- `tests/cpp/ExitCheck.cpp` runs a query through a small shared library (`ExitProbe.cpp`) and checks that the process
  ends afterwards.
- `wasm/test/*.test.mjs`: the WebAssembly package and structured model-construction API end to end, in Node.js.
- The tests of the archive and the workbook (`tests/cpp/results/ArchiveTest.cpp`, `XlsxTest.cpp`) write tables and
  read them back (the workbook through `io::readZip`).
- `tests/cpp/results/ArchiveModelTest.cpp` sends the main validation models through native columns and compares card
  tables and exported `.oos` text. It also checks exact values, source precision, parts, keys and pending defaults.
  API and WebAssembly cases cover model-only, result-only and combined archives, including copying an unloaded model.

The diagrams are committed SVG images. See the [documentation maintenance guide](documentation.md#architecture-images)
for their editable specifications and regeneration command.
