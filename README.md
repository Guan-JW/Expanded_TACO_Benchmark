# Expanded TACO Lifting Benchmark Suite

A benchmark suite for evaluating **C-to-TACO tensor lifting**: translating legacy,
low-level C tensor code into equivalent tensor index notation accepted by the
[TACO](https://github.com/tensor-compiler/taco) compiler. Each task is a lifting
problem from a C function to a single TACO tensor expression, validated by
input–output examples under an observational-equivalence setup.

This suite **extends**, and is fully backward-compatible with, the benchmark
collection used in prior C-to-TACO lifting work:

- **C2TACO** — *Lifting Tensor Code to TACO.*
- **Guided Tensor Lifting** — STAGG ([arXiv:2504.19705](https://arxiv.org/abs/2504.19705),
  [code & data](https://github.com/BugBugSurvival/Guided-Tensor-Lifting/tree/main/lifting/data)).

Every benchmark from the prior suites is retained **unchanged**, so any result
reported on the original set remains directly reproducible here. The expansion
only **adds** tasks; it removes and modifies nothing.

---

## 1. Suite at a glance

| Category | Programs | Origin | Domain |
|---|---:|---|---|
| `artificial`  | 10 | inherited     | controlled tensor-algebra kernels with known ground truth |
| `dsp`         | 15 | inherited     | DSP library vector/matrix routines |
| `darknet`     | 14 | inherited     | neural-network kernels |
| `mathfu`      | 12 | inherited     | math-library elementwise/vector routines |
| `blas`        |  6 | **expanded (+3)** | BLAS-style linear algebra |
| `dspstone`    |  7 | **expanded (+2)** | DSPStone signal-processing benchmarks |
| `utdsp`       |  7 | **expanded (+1)** | UTDSP signal-processing benchmarks |
| `simpl_array` |  6 | **expanded (+1)** | simplified array-manipulation tasks |
| `makespeare`  |  5 | **expanded (+4)** | integer-array reduction programs |
| `llama`       |  7 | **expanded (+1)** | transformer/LLM inference kernels |
| `sparse`      |  7 | **new category**  | sparse tensor algebra (CSR/CSC) |
| `tensor3d`    |  4 | **new category**  | higher-order (3-D+) tensor contractions |
| **Total**     | **100** | | |

**Composition.** 10 artificial + 90 real-world = **100 lifting tasks**.
The prior suites contributed **77** of these (10 artificial + 67 real-world,
where the 67 comprise 61 C2TACO-derived kernels and 6 Llama kernels). The
expansion contributes **23 net-new real-world tasks**.

---

## 2. Why expand the suite?

The original C2TACO/Guided-Tensor-Lifting suite is well established but has two
structural limitations as a stress test for powerful agentic systems:

1. **It is almost entirely dense and low-order.** TACO's *defining* capability
   is sparse and higher-order tensor algebra, yet the original suite contains no
   sparse benchmarks and only a handful of operations above two dimensions. A
   lifting evaluation that never exercises sparse access patterns or order-3
   contractions leaves TACO's most important target space untested.
2. **Several real-world domains were represented by only one or two kernels**,
   making per-domain accuracy noisy and easy to over-fit.

The expansion is designed to close these gaps **without changing the evaluation
protocol** — every new task is authored in the same low-level C style, lifted to
a single TACO expression, and validated by random input–output examples, exactly
as in the original suite. The additions are organized around four themes.

### Theme A — Sparse tensor algebra (`sparse/`, new)
Kernels written against compressed storage (CSR/CSC: `*_vals`, `*_col`,
`*_row_ptr`) rather than dense flat arrays: sparse matrix–vector and
matrix–matrix products (SpMV, SpMM), sampled dense–dense matrix multiply
(SDDMM), and mixed dense/sparse format compositions. These force the lifter to
recover tensor structure from **indirect, data-dependent indexing**
(`x[A_col[p]]`, `A_row_ptr[i]..A_row_ptr[i+1]`) instead of affine loop bounds —
the regime TACO was built for and the one the original suite omitted entirely.

### Theme B — Higher-order tensor contractions (`tensor3d/`, new)
Order-3+ kernels from the tensor-decomposition literature: matricized
tensor-times-Khatri-Rao product (MTTKRP), tensor-times-matrix (TTM), and batched
matrix multiply, recovered from **flattened 3-D memory accesses**
(`B[i*K*L + k*L + l]`). These test whether a lifter can reconstruct
multi-dimensional tensor shape and the correct contraction indices from a single
flat buffer.

### Theme C — Multi-statement / composed kernels
Tasks whose source contains multiple loop nests producing intermediate tensors
(e.g. chained matrix products with explicit temporaries). These move beyond the
"one C function → one elementary expression" assumption and test recovery of
**composed** tensor computations, including dead-temporary elimination.

### Theme D — Deeper coverage of existing real-world domains
Additional kernels filling out under-represented domains already present in the
original suite — more complete BLAS coverage (e.g. AXPY, symmetric rank update),
further DSPStone/UTDSP signal-processing routines, more Makespeare integer-array
reductions, and an additional transformer-attention kernel for the Llama family.
This raises per-domain task counts so that domain-level accuracy is statistically
meaningful rather than determined by a single program.

---

## 3. Design principles

The expansion follows the same construction methodology as C2TACO, so the new
and inherited tasks are interchangeable in any experiment:

- **Same task shape.** Input is a C function; the target is one TACO tensor
  expression in Einstein-summation form (repeated right-hand-side indices absent
  from the left denote reductions). Example: a row–vector dot product lifts to
  `a(i) = b(i,j) * c(j)`.
- **Same source style.** Programs use the low-level idioms found in legacy
  numerical and signal-processing C — nested loops, scalar temporaries, flattened
  multidimensional arrays, pointer arithmetic, and post-increment pointer
  updates — so the tensor structure is *implicit* in the loop nests and
  memory-access expressions rather than explicit.
- **Same validation protocol.** Correctness is checked behaviorally: random
  concrete inputs are run through the reference C implementation, and a candidate
  TACO expression is accepted only if it reproduces the outputs under
  observational equivalence before any stronger checking.
- **Difficulty by construction, not obfuscation.** New tasks are harder because
  they encode richer latent tensor algebra (sparsity, higher order, composition),
  not because they are artificially convoluted.

---

## 4. Repository layout

```
benchmarks/
├── artificial/    # controlled kernels with known ground-truth TACO
├── blas/          # BLAS-style linear algebra
├── darknet/       # neural-network kernels
├── dsp/           # DSP library routines
├── dspstone/      # DSPStone signal-processing benchmarks
├── llama/         # transformer / LLM inference kernels
├── makespeare/    # integer-array reductions
├── mathfu/        # math-library vector routines
├── simpl_array/   # simplified array-manipulation tasks
├── sparse/        # sparse tensor algebra (CSR/CSC)        [new]
├── tensor3d/      # higher-order tensor contractions       [new]
└── utdsp/         # UTDSP signal-processing benchmarks
```

Each `*.c` file is one self-contained lifting task: a single C function whose
behavior defines the target tensor computation.

---

## 5. Provenance and citation

This suite is a strict superset of the benchmarks released with C2TACO and
Guided Tensor Lifting. If you use it, please cite the originating work:

- C2TACO — *Lifting Tensor Code to TACO.*
- Guided Tensor Lifting (STAGG), arXiv:2504.19705 —
  <https://arxiv.org/abs/2504.19705>

and acknowledge this expanded suite for the sparse, higher-order,
multi-statement, and extended-domain tasks described above.
