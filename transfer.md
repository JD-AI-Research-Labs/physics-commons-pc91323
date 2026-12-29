# Restoring the whole unit circle at the same order

Let $M_r$ require universal cancellation through order $r$ and nonzero alternating response. Let $N_r$ require the same cancellation and no unit-circle zero except at 1. We prove
$$
 0\le N_r-M_r=O(\theta^r)
 \qquad\text{for every }\theta>\sqrt{2}\,63^{1/12}.
$$
The threshold is less than $1.998$. The starting pair may be a different minimizing pair at every order, with no reciprocity assumption. We use [Zhang and Cui's block template](https://github.com/DelicateNorman/michelson-blind-frequencies/blob/983e561eabc39feae30b4cc9c93990d4afe93e00/proof.md) and [Cao's dyadic observation](https://github.com/gitchw/physics-commons-contributions/blob/a044736101f4995523c4ae7bcac2a003e2eb9548/pc91323/submission/solution.md). Our joining argument varies both the spacing within a short auxiliary pair and the shift of that pair.

## 1. The input filter

We may assume $\sqrt{2}\,63^{1/12}<\theta<2$. Put $L=\lceil\theta^r\rceil$. Throughout the proof $r$ is sufficiently large. Write $n=M_r$, with response $F$. From the affine test and the odd-spacing construction in [the main argument](overlap.md),
$$
 2^r\le n\le (4/3)2^r,\qquad
 |F(-1)|=2^r.
$$
Every integer response $P$ of order $r$ with this absolute value satisfies $P=(1-z)^r H$ for an integer polynomial with $H(-1)=\pm1$. Such a $P$ cannot vanish at a nontrivial root of unity of power-of-two order. For orders $2^j$ with $j\ge2$ the factor $z^{2^{j-1}}+1$ would divide $H$ and would contribute 2 at $-1$. Order two itself is immediate.

## 2. A short auxiliary pair avoiding the moving set of zeros

We construct a pair of order $r$ of length $o(L)$ with response $G$ satisfying $G(-1)=0$ and sharing no unit root with $F$ except 1.

Choose fixed $a>1/2$ close enough to $1/2$ and $\eta>0$ small enough that
$$
 2^a (63+62\eta)^{(1-a)/6}<\theta .
$$
Start from $AB,BA$ and double by appending the swapped pair without padding up to order $m=ar+O(1)$ with $m\equiv r\bmod 6$. Length is $2^m$. The response is $\prod_{i=0}^{m-1}(1-z^{2^i})$, with only dyadic zeros on the circle, including $-1$.

Use the 63 coefficients of Zhang and Cui in ascending powers,
~~~text
-+-++--++0+--+-0+--+--+-+0+-++-0-++-+0+-+--+--+0-+--+0++--++-+-
~~~
where each sign denotes a signed one. The polynomial $T$ vanishes through derivative five at 1. Its only root-of-unity orders are $1,2,4,8$. The [finite check](check.py) proves these statements by integer moments and division. The bound $\varphi(q)\ge\sqrt{q/2}$ follows by multiplying the prime-power factors of $\varphi(q)^2/q$, each at least one except possibly the factor at 2 which is at least $1/2$.

At any current order $j\ge m$ and length $l$, choose a prime $D\in[l,(1+\eta)l]$. Pad the pair on the right identically to length $D$. Take 63 copies, using the ordered pair for a plus, its exchange for a minus and the second word twice for a zero. Remove the last common padding. This multiplies the response by $T(z^D)$, with new length $62D+l$. The order increases by at least six. Indeed the two padded pullbacks have the form $1+X+Y,1+X$ with $X=O(\epsilon)$ and $Y=O(\epsilon^{j+1})$. Terms with at least two $Y$ start beyond degree $j+6$ for $j\ge5$. The difference of coefficients for $X^b Y X^c$ sums the signed weights at indices $i$ multiplied by
$\binom{i}{b}\binom{62-i}{c}$, which gives zero if $b+c\le5$. Removing the common suffix preserves order by formal invertibility.

Here is why each $D$ can be chosen to avoid new shared roots even for varying $F$.

* For a root of unity of order $q>1$ of $F$, the order is not dyadic. If raising to $D$ made it a root of $T$, we would need $q\in\{D,2D,4D,8D\}$. Each excluded prime therefore consumes at least $D-1$ degrees of $F$ in distinct cyclotomic factors, for large odd $D$. This excludes $O(n/l)$ primes.
* If $\alpha$ is a root of $F$ on the circle that is not a root of unity, we must avoid $\alpha^D=\beta$ for any root $\beta$ of $T$. For every fixed such non-torsion $\beta$, the polynomial $x^D-\beta$ is irreducible over $K=\mathbb Q(\beta)$ for all sufficiently large prime $D$. In fact if a monic factor has degree $0<k<D$, the product $c\in K$ of its roots satisfies $c^D=\beta^k$. Bézout's identity makes $\beta$ a $D$-th power in $K$. This happens for only finitely many $D$. Any such $D$-th root in $K$ is an algebraic integer because $T$ is monic up to sign. Its degree and the absolute values of its conjugates are bounded independently of $D$. Its minimal polynomial therefore has bounded integer coefficients, giving finitely many possibilities. A repetition at distinct exponents makes $\beta$ a root of unity.
* Consequently each offending $\alpha$ has degree at least $D$. There are at most $O(n/l)$ such irreducible factors of $F$ over the rationals. A single factor excludes at most $\deg T$ primes. Fix one of its roots $\alpha$ witnessing a failure. For every prime excluded by this factor, $T(\alpha^D)=0$ by rational conjugacy, while its powers are all distinct.

Since $l\ge2^{ar+O(1)}$, $n/l=o(l/\log l)$ uniformly. The prime number theorem supplies enough choices. After $(r-m)/6$ steps the length is at most $2^m(63+62\eta)^{(r-m)/6}=o(L)$ as asserted.

## 3. Random spacings and signs

Independently choose a prime $p$ uniformly in $[L,2L]$, an integer $t$ uniformly in $[n,n+L-1]$, and a uniform sign $\sigma$. Consider
$$
 P(z)=F(z)+\sigma z^t(1-z^p)G(z).
$$
All three pairs fit without overlap, using common filler, and swapping the auxiliary pairs to realize the signs. The length is at most $n+4L$, cancellation order at least $r$, and $|P(-1)|=2^r$. Thus dyadic orders remain protected.

Discard primes for which $F$ vanishes at a primitive $p$-th root. At most $n/(L-1)$ primes are discarded, a probability $O(n\log L/L^2)=o(1)$. For every other prime, $F$ and $H_p=(1-z^p)G$ have no shared unit root except 1.

For fixed such $p$ use the Laurent polynomial
$$
 A_p(z)=F(z)F(1/z)-H_p(z)H_p(1/z).
$$
It is nonzero at $-1$. After clearing negative powers it is an integer polynomial of degree $O(n)$ and coefficient sum in absolute value $O(n^2)$. Every possible unit-circle cancellation is a root of this polynomial.

## 4. Roots that are not roots of unity

There are $o(L)$ different irreducible factors of the cleared polynomial with non-torsion unit roots. To see this take primitive integer factors with positive leading coefficient. The Mahler measure of a polynomial is the absolute leading coefficient times the product of $\max(1,|\alpha|)$ over its roots counted with multiplicity. It is multiplicative and bounded by the coefficient absolute sum by Jensen's formula, so the total logarithmic measure is $O(\log n)$.

Factors of degree greater than $\sqrt n$ number $O(\sqrt n)$ by degree. For smaller degrees $d$, nonmonic factors have measure at least 2. A monic irreducible factor with a non-torsion unit root has degree at least two and measure greater than $1+1/(52d\log(6d))$ by Blanksby and Montgomery, see [Smyth, §4.1](https://arxiv.org/pdf/math/0701397). This bounds the number of these factors by $O(\sqrt n\log^2 n)=o(L)$.

For fixed sign each such factor forbids at most one $t$. If it divides two candidate responses at distinct shifts then evaluating at one non-torsion unit root would give a repeated power, since both summands are nonzero there. Consequently this source of failure has probability $o(1)$ uniformly in the retained primes and in the sign.

## 5. Roots of unity

For each order $q\ge3$ that is not dyadic, test a single primitive root $\zeta=\exp(2\pi i/q)$. All its conjugates vanish together for an integer polynomial. At a cancellation,
$$
 |1-\zeta^p|=|F(\zeta)/G(\zeta)|,\qquad
 \sigma\zeta^t=-F(\zeta)/H_p(\zeta).
$$
The denominators are nonzero by the exclusions above. The first equation allows at most two residues of $p$ modulo $q$, since the cosine is fixed. For each such residue the second allows at most one residue of $t$ per sign. When $q$ is odd at most one of the two signs works, since $-1$ is not a $q$-th root.

* For $q>L$ first fix the prime. All the relevant cyclotomic factors divide the cleared $A_p$. Since each has degree at least $\sqrt{L/2}$, there are $O(n/\sqrt L)$ possible orders. One shift residue covers at most one of our shifts. This costs $O(n/L^{3/2})=o(1)$ in probability.
* For $(\log L)^2<q\le L$ the probability for a given order is $O((\log L)/q^2)$. Indeed at most $2(L/q+1)$ integers in the prime interval pass the first test, and at most $L/q+1$ shifts pass the second for a fixed sign and prime. The prime interval contains asymptotically $L/\log L$ primes. Summation gives $o(1)$.
* For $q\le(\log L)^2$ the [Siegel–Walfisz theorem, as stated by Harper on p. 11](https://warwick.ac.uk/fac/sci/maths/people/staff/harper/elementarymethodsnotes2.pdf#page=11) gives probability $(1+o(1))/\varphi(q)$ per reduced prime residue uniformly by differencing at the interval ends. All sampled primes are larger than $q$. Each shift residue has probability at most $(1+o(1))/q$ uniformly. These estimates are for the unconditioned sample, counting only failures with a retained prime.

The small orders therefore cost at most $(1+o(1))S$ where
$$
 S=\sum_{\substack{q\ge3\\q\ \mathrm{not\ dyadic}}}
 \frac{1+{\bf1}_{2\mid q}}{q\varphi(q)}<0.82.
$$
Indeed the sum through $10^4$ is less than $0.752$ by the integer check in [check.py](check.py). The remaining terms sum to at most $4\sqrt 2/100$ by the totient bound and integral comparison.

The total failure probability is strictly less than one for sufficiently large $r$. There is therefore a choice giving the full response requirement at cost at most $4L$ beyond the relaxed minimum. This proves the claimed same-order bound. It supplies no numerical threshold for the asymptotic estimate.
