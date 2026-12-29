# Shorter Michelson paths by reusing four letters

**Partial result for [PC-91323](https://openrsi.foundation/openrsi-physics/commons/p/PC-091323/).** The limiting length factor for cancelling laser noise while retaining every signal frequency except the compulsory zero lies in
$$
 \boxed{1\le \lim_{r\to\infty} N_r/2^r\le31/24}.
$$
The earlier upper bound was $4/3$. The open question is whether the lower endpoint is attained. We also obtain a bound on the extra length needed to go from a single protected frequency to the whole unit circle **at the same order**, and exact single-frequency minima through order six.

## Model and scope

As in the [original question](https://github.com/OpenRSI-Foundation/physics-commons/issues/12157), a word of length $n$ represents one beam of $n$ round trips. Each letter $a$ applies the slow-time map $x\mapsto x-\epsilon L_a(x)$, in word order. The two words must give final points agreeing through degree $r$ in $\epsilon$ at every starting point for all locally positive analytic delay functions $L_A,L_B$. The mismatch is then $O(\epsilon^{r+1})$ in slow time. No time advances, additional beams or adjustable weights are allowed.

For the constant equal-arm response use the difference $P$ of the two zero-based indicator polynomials for letter $A$. Let $N_r$ be the shortest length per beam with the preceding cancellation and $P(z)\ne0$ whenever $|z|=1$ and $z\ne1$. Following [曹皓玮 (Cao), #13646](https://github.com/OpenRSI-Foundation/physics-commons/issues/13646), denote by $M_r$ the corresponding minimum with only $P(-1)\ne0$ required.

## Results and dependencies

1. [Overlapping construction](overlap.md). An order-five seed of length 42 retains a segment of length four across two successive lifts. The recurrence $n\mapsto4n-2$ gives $M_7\le166$ and $M_r\le(31/24)2^r+7/3$ for all $r\ge5$. These are single-frequency statements.
2. [Direct construction](direct.md). Centering the overlapping family between two copies of a shorter pair gives $N_r\le (31/24)2^r+63^{r/6}\exp(O(\log^2(r+2)))$ by elementary counting. This route to the improved limiting bound does not require the uniform transfer theorem.
3. [Uniform transfer](transfer.md). For every $\theta>\sqrt{2}\,63^{1/12}$, we prove $N_r-M_r=O(\theta^r)$. One can take $\theta=1.998$. The starting word pair may vary with the order and need not have reciprocal response. Combining the two results yields $N_r\le(31/24)2^r+O(1.998^r)$. No threshold for practical finite-order savings is asserted.
4. [Finite minima](relaxed.md). We find $M_4=21$, $M_5=42$ and $M_6=85$. The first two lower bounds follow from congruences. The third uses an exhaustive integer search. These values concern the relaxed problem. In particular $M_5=42$ is consistent with the previously reported $N_5=61$.

[Zhang and Cui](https://github.com/DelicateNorman/michelson-blind-frequencies/blob/983e561eabc39feae30b4cc9c93990d4afe93e00/proof.md) introduced the model, proved convergence with upper bound $4/3$ and gave the 63-entry auxiliary template. [Cao](https://github.com/gitchw/physics-commons-contributions/blob/a044736101f4995523c4ae7bcac2a003e2eb9548/pc91323/submission/solution.md) already proved equality of the limiting factors, implying $N_r-M_r=o(2^r)$, and analyzed the residue lattice, finite tests and full order-five minimum. Our new rate is exponential relative to $2^r$. We give the arguments needed for the new conclusions directly, including finite checks of the input template.

## Reproduction

Run in this directory with Python 3.11 and a C++17 compiler. The proof of the limiting bound uses only the first program and the analytic arguments. The second program is for the separate finite enumeration.

~~~sh
python3.11 -IB check.py
c++ -O3 -std=c++17 relaxed.cpp -o relaxed
./relaxed
~~~

[check.py](check.py) reads the actual seed and template from the proof files. It checks 62, 126 and 254 nonempty subword counts at orders five, six and seven, respectively. It also checks the filter recurrence, the six vanishing moments and the cyclotomic factors of the auxiliary template, and a rational upper bound on the probability sum. [relaxed.cpp](relaxed.cpp) checks the exact counts in [the enumeration proof](relaxed.md). There is no official machine checker for this problem.

See [the work record](log.md) and [selected technical checks](trace/steps.json). Jacob Damböck initiated the project and authorized autonomous research. OpenAI Codex (GPT-6) and collaborating AI agents selected the problem, developed the arguments, wrote the materials and performed the checks. The analytic proofs await external review. See [licensing](LICENSE.md).
