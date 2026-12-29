# The relaxed minima through order six

Let $M_r$ denote the minimum common beam length under the order-$r$
delay condition with the single response requirement $P(-1)\ne0$.
We obtain
$$
                  M_4=21,\qquad M_5=42,\qquad M_6=85.
$$
The first two lower bounds have short proofs by congruences. For the third
we give a complete finite enumeration in [relaxed.cpp](relaxed.cpp).
These values agree with the odd-spacing construction. They do not decide
the asymptotic question.

We use the formulation and odd-spacing lift of
[Zhang and Cui, §§1–4](https://github.com/DelicateNorman/michelson-blind-frequencies/blob/983e561eabc39feae30b4cc9c93990d4afe93e00/proof.md).
The relaxed minimum, residue lattice and affine and quadratic tests are
from [曹皓玮 (gitchw), §§1–3 and 6](https://github.com/gitchw/physics-commons-contributions/blob/a044736101f4995523c4ae7bcac2a003e2eb9548/pc91323/submission/solution.md). The test on the two parity classes
below allows us to discard most partial assignments before pairing them.

## Normalization and the parity test

Starting with $AB,BA$, append swapped copies after identical filler at
the smallest odd offset $b$ at least the current length. This cancels the
first possible mismatch because each word acts as the identity at
order zero. The response is multiplied by $1-z^b$, doubling
its value at $-1$. The lengths through order six are $2,5,10,21,42,85$.

For a lower bound it suffices to check $n=20,41,84$, respectively.
A shorter solution can be extended to the specified length by identical
final letters. For $c_j=[u_j=A]-[v_j=A]$ put $P(z)=\sum_j c_j z^j$.
Testing delays $b_a+x$ at zero with distinct positive intercepts gives
a mismatch equal to $-\epsilon(b_A-b_B)$ times the reversed filter
evaluated at $1-\epsilon$. Thus $(1-z)^r$ divides $P$ over the integers.
After swapping beams as necessary $P(-1)=2^r$, since $n<2^{r+1}$.

Define $d_j=1-(-1)^j c_j\in\{0,1,2\}$ and
$$
 E(y)=\sum_{2i<n}(1-d_{2i})y^i,\qquad
 O(y)=\sum_{2i+1<n}(1-d_{2i+1})y^i.
$$
Since $P(z)=E(z^2)-zO(z^2)$, both polynomials take the value
$2^{r-1}$ at 1. In Taylor series with $x=y-1$ and the square root
with constant term one, the moment condition is exactly
$$
                 E(y)\equiv\sqrt y\,O(y)\pmod{x^r}.                 \tag{1}
$$
Indeed $\sqrt{1+x}-1$ has a simple zero at zero. In particular,
**each** of $E(y)/\sqrt y$ and $\sqrt y\,O(y)$ must separately have
integer coefficients through degree $r-1$ in $x$.

## An all-order obstruction at the fourth roots of unity

For any shortest relaxed pair we have $|P(-1)|=2^r$ by the general
odd-spacing bound, so $P=(1-z)^r H$ with $H(-1)=\pm1$.
Then $H(i)$ is nonzero modulo $1-i$ since $i\equiv-1$ there.
Its real and imaginary parts have opposite parity. Put $D=n-2^r$,
$e=\lceil D/2\rceil$, $o=\lfloor D/2\rfloor$. After the same orientation
the even and odd deficits total $e,o$ respectively. The unmodified
alternating sum on each side has modulus at most one at $y=-1$.
For $r\ge2$ its modulus is 1 exactly when that side's deficit is odd,
since $2^{r-1}$ is even. By $P(i)=E(-1)-iO(-1)$,
$$
 |\Re P(i)|\le e+[e\text{ odd}],\qquad
 |\Im P(i)|\le o+[o\text{ odd}].
$$
For even $r$ at least one component has magnitude at least $2^{r/2}$
because $(1-i)^r$ is a power of two times a unit. Thus
$e\ge2^{r/2}-1$. For odd $r$ both components have magnitude at least
$2^{(r-1)/2}$ by opposite parity and the extra factor $1-i$, hence
$o\ge2^{(r-1)/2}-1$. This proves
$$
 M_r\ge 2^r+
 \begin{cases}
  2^{1+r/2}-3 & r\ge2\text{ even},\\
  2^{(r+1)/2}-2 & r\ge3\text{ odd}.
 \end{cases}
$$
This gives $M_2=5,M_3=10,M_4=21$ by the matching construction.
Also $M_1=2$ by divisibility. For the full problem the third-root
bound in the cited proof of Cao is stronger at high orders.

## A direct exclusion at order five

Write $S_k$ for the coefficient of $x^k$ in $O(1+x)$. A deficit of two
at an index is counted twice.

**Order five.** Consider only $O$, with twenty positions, $S_0=16$
and four deficits at indices $j_1,\ldots,j_4$. We have
$$
 S_1=190-\sum_a j_a,\qquad S_2=1140-\sum_a\binom{j_a}2.
$$
The coefficient of $x^3$ in $\sqrt y\,O$ gives $S_1\equiv0\pmod4$.
Its coefficient of $x^4$ is
$S_4+S_3/2-S_2/8+S_1/16-5S_0/128$. Multiplying by 16 and reducing
modulo 8 gives $S_1-2S_2\equiv2\pmod8$. Since
$j-2\binom j2=1-(j-1)^2$, this is equivalent to
$\sum_a(j_a-1)^2\equiv0\pmod8$. The number of odd bases is divisible
by four by reduction modulo 4. Four odd squares sum to 4 modulo 8,
so all $j_a-1$ are even. Dividing by four now shows
$\sum_a(j_a-1)/2$ is even. Thus $\sum_a j_a\equiv0\pmod4$,
contradicting $S_1\equiv0\pmod4$.

## Enumeration of all filters

The same algorithm runs at all three orders. No symmetry constraint is
imposed, and leading and trailing zeros are allowed.

Let $t_g=\sum_{j\equiv g\pmod3}c_j$ for $g=0,1,2$. We first show
$t=0$. Let $S$ cyclically shift triples, and put $D=I-S$. Reduction
modulo $z^3-1$ gives $t\in D^r\mathbb Z^3$. The image of $D$ is the
zero-sum lattice $\Lambda$ and $D^2=-3S$ there. A nonzero vector in
$\Lambda$ has $\ell^1$ norm at least 2. In $D\Lambda$ its entries are
congruent modulo 3, so its norm is at least 4 because norm 2 would
give a permutation of $(1,0,-1)$. The resulting lower bounds on a
nonzero $t$ at orders $4,5,6$ are $12,18,36$. But $t$ differs from
the residue sums of $(-1)^j$ by at most $\sum d_j=n-2^r$ in norm.
The alternating residue sums have norms $2,1,0$ at the three lengths.
This gives upper bounds $6,10,20$, respectively, proving the claim.

The program divides the positions on each parity side into the three
classes of the original index $j$ modulo 3. If their sizes are
$m_{0g},m_{1g}$, write $e_g,o_g$ for their deficit totals on the even
and odd sides. Loop over all nonnegative triples with
$\sum_g e_g=\lceil n/2\rceil-2^{r-1}$. The equations $t_g=0$ force
$o_g=e_g+m_{1g}-m_{0g}$. Discard triples outside the class capacities
of two per position. Within a class, enumerate nondecreasing lists of
positions with the assigned total length, each position occurring at
most twice. This generates each possible deficit vector once.

For each parity class the column at $j$ is the vector of Taylor
coefficients of $y^{\lfloor j/2\rfloor}$ through degree $r-1$,
multiplied as a truncated series by the first factor for even positions
and by the second for odd positions.
$$
 \begin{array}{c|rrrrrr}
 256/\sqrt y&256&-128&96&-80&70&-63\\
 256\sqrt y &256&128&-32&16&-10&7
 \end{array}
$$
Subtract the deficit-weighted columns from the sum of all columns on
that side. The parity test requires every component of the result to
vanish modulo 256. To implement the test, index one of the three class
lists by its deficit sum vector modulo 256. For every choice in the
other two lists retrieve all matching rows from the indexed list.
Divide the resulting integral vector by 256 to obtain $E/\sqrt y$ or
$\sqrt y\,O$. On the odd side multiply once more by $1/\sqrt y$ to
recover $O$. Match the two sides by equality of the complete integer
vectors $E/\sqrt y$ and $O$. This is precisely (1). All equal-key rows
are retained in every lookup. Each reconstructed filter is checked
again for $P(-1)=2^r$ and the $r$ vanishing binomial moments.

## Completing the beams

Write the two letter signs, with $A=+1$ and $B=-1$, as $h_i+c_i$ and
$h_i-c_i$. At differing letters $h_i=0$. At an agreement $h_i=\pm1$.
For the affine delays $L_w(x)=1+\lambda w+(1+\mu w)x$ and initial
point zero, the exact output is
$$
 -\epsilon\sum_i(1+\lambda w_i)\prod_{j>i}(1-\epsilon(1+\mu w_j)).
$$
The coefficients of $\lambda\mu\epsilon^{k+2}$ force
$$
 \sum_{i:c_i=0} h_i\sum_{j:c_j\ne0}c_j
      \binom{n-2-\min(i,j)}k=0,\qquad 1\le k\le r-2.
$$
Indeed the earlier selected index supplies the intercept and the later
one the perturbed slope. The remaining $k$ slopes may be chosen
anywhere after the earlier index except at the later one. The $k=0$
condition follows from $\sum c_j=0$. Enumerate sign assignments on two
halves of the free positions and join all opposite vectors of sums.

For each resulting ordered pair take the quadratic delays
$L_A=1+x+x^2$, $L_B=2-x+3x^2$, positive near zero. Starting at $X=0$,
iterate $X\gets X-\epsilon L_w(X)$ through degree $r$ modulo 1000003,
using descending degree and canonical nonnegative residues. A differing
coefficient modulo this integer certifies a difference over the integers.
No positive conclusion is drawn from modular agreement.

## Reproduction and counts

From the directory containing the source, run

~~~sh
c++ -O3 -std=c++17 relaxed.cpp -o relaxed
./relaxed
~~~

The single-threaded run took about 7 seconds excluding compilation on
one arm64 system with Apple Clang 21. No external libraries are required.

~~~text
r n even odd filters affine survivors
4 20 4 4 0 0 0
5 41 364 0 0 0
6 84 10065534 10065534 394 3560 0
~~~

The even and odd columns count the partial assignments passing the
separate parity tests over all compatible deficit triples. The next
columns count full filters, ordered beam pairs passing the stated
affine equations and pairs surviving the modular quadratic test. In
particular all 3,560 possible completions at order six fail a necessary
test. Together with padding and the upper bounds this gives the three
claimed minima.

The implementation assumes at least 32-bit standard integers and uses
signed 64-bit arithmetic for moments. On either side there
are at most 42 columns. A raw entry is at most $\binom{41}5$ and each
scaled entry at most $6\cdot256\binom{41}5$. The full sum and at most
ten deficit subtractions use at most 52 such terms. Dividing by 256
before the second multiplication keeps even that intermediate below
$10^{13}$. The direct moment and signed affine sums are bounded by
$84^2\binom{84}5<10^{13}$. Each modular update uses at most four products
of residues with coefficient at most three and has magnitude below
$2\cdot10^{13}$. The signature packs six bytes into 64 bits. Unsigned
hash arithmetic affects only bucket selection, and full keys are
compared. All zero-survivor and consistency checks run even when
assertions are disabled.
