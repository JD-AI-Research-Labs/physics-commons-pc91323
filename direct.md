# An elementary direct route for the overlap family

This gives the following stronger remainder for the **specific** construction in [overlap.md](overlap.md), independently of the general theorem in [transfer.md](transfer.md),
$$
 N_r\le \frac{31}{24}\,2^r+63^{r/6}\exp\!\left(O(\log^2(r+2))\right).
$$
It applies to the explicit sequence of pairs. For arbitrary shortest relaxed pairs the uniform transfer theorem gives different information.

## Two properties of the main response

The seed response is exactly
$$
 \prod_{b\in\{1,5,7,9,19\}}(1-z^b).
$$
This identity can be checked by expansion or by [check.py](check.py). All subsequent offsets in the recurring two lifts are odd. Thus the main response $F$ at order $r$ is a product of $r$ factors $1-z^b$ with odd $b$. It has degree $d$ equal to its path length minus one, and has reciprocity sign $(-1)^r$, meaning $z^dF(1/z)=(-1)^rF(z)$. Every nontrivial unit zero has odd order dividing some $b$.

Let $\mathcal P$ be the set of odd primes dividing any of those $b$. Its size $k$ is $O(r^2)$ because every $b$ is $O(2^r)$.

## Short gaps in the sieve

Uniformly over these prime sets, if we forbid one residue class modulo each prime, every interval of
$$
 H=\exp(O(\log^2(r+2)))
$$
successive integers, with a sufficiently large choice of the constant and rounding up, contains a permitted integer. For $k=0$ this is immediate. Otherwise order the primes increasingly, so the $j$-th prime is at least $j+1$. Then
$$
 \sum_{p\in\mathcal P}\frac1p\le \log(k+1),\qquad
 \prod_{p\in\mathcal P}(1-1/p)\ge \frac1{k+1}.
$$
Truncate inclusion-exclusion at odd depth $J$ between $20\log(k+2)$ and $20\log(k+2)+2$. This gives a lower bound. By the Chinese remainder theorem every intersection has size its expected fraction of $H$ up to an error of at most one. There are at most $(k+1)^J$ retained terms, by encoding a subset by its sorted elements padded with zeros. The discarded density in absolute value is at most
$$
 \sum_{j>J}\frac{\log^j(k+1)}{j!}
 \le \sum_{j>J}(e/20)^j<\frac{1}{2(k+1)}.
$$
Thus any $H>2(k+1)^{J+1}$ suffices. One common value of $H$ works for all the steps.

## A centered auxiliary response

Use the construction of [Zhang and Cui, §5](https://github.com/DelicateNorman/michelson-blind-frequencies/blob/983e561eabc39feae30b4cc9c93990d4afe93e00/proof.md) as detailed in §2 of [transfer.md](transfer.md), with different choices of spacings. Start at order one with $AB,BA$. Take ordinary lifts to an initial order $m\in\{5,\ldots,10\}$ congruent to $r$ modulo six, then take $(r-m)/6$ template steps. We need only $r\ge10$. For both kinds of steps from length $l$ choose a spacing $D\in[l,l+H-1]$ avoiding zero modulo all primes in $\mathcal P$. Ordinary lengths grow to at most $2l+H$ and template lengths to at most $63l+62H$. Thus the final auxiliary response $G$ has length $g+1=O(H\,63^{r/6})$, where $g$ is its degree.

An ordinary factor $1-z^D$ reverses the reciprocity sign. The template is palindromic, so $T(z^D)$ preserves it while adding six orders. Hence $F$ and $G$ have the same reciprocity sign. They have no common unit zero other than one, because at each nontrivial root of $F$ raising to $D$ preserves its odd order, and $T$ has no odd root-of-unity order greater than one.

## Two copies around the main pair

Choose $M\in[g+1,g+H]$ such that $K=2M+d-g$ is nonzero modulo every prime of $\mathcal P$. This forbids just one residue per prime since all are odd. Use
$$
 P(z)=G(z)+z^M F(z)-z^K G(z).
$$
This is a **single pair** of words. Concatenate the auxiliary pair, the main pair and the exchanged auxiliary pair, inserting the necessary identical fillers. Since $K-(M+d)=M-g\ge1$ the copies fit. The order is at least $r$ by composition of equal-order pairs.

For $z=e^{ix}$, center the expression by multiplying by $e^{-i(M+d/2)x}$. The result is
$$
 e^{-idx/2}F(e^{ix}) -2i\sin(Kx/2)e^{-igx/2}G(e^{ix}).
$$
The two centered polynomial values are both real for even $r$ and both purely imaginary for odd $r$, by reciprocity. Therefore a zero requires $F(z)=0$ and either $G(z)=0$ or $z^K=1$. The coprimality conditions preclude both possibilities except at 1. The total length is $2M+d+1$. Using the bound on $g$ and the length of the main pair proves the assertion.
