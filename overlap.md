# Reusing a common end in a Michelson pair

[曹皓玮 (Cao) posted the reusable ABBA construction on #13646](https://github.com/OpenRSI-Foundation/physics-commons/issues/13646#issuecomment-8186330460) on 29 December 2026 at 13:01 UTC. The [addendum at b57c496](https://github.com/gitchw/physics-commons-contributions/blob/b57c496b11398b1eb06d999508144379d476564d/pc91323/addendum/README.md) already gives $M_7\le166$ and $\lim_{r\to\infty}N_r/2^r\le31/24$. We use these as prior bounds. This note gives a length-42 starting pair for the [centered construction](direct.md). The [same-order transfer rate](transfer.md) and the [exact relaxed minima](relaxed.md) are separate results.

Use the slow-time pullbacks $D_a f(x)=f(x-\epsilon L_a(x))$ on analytic functions. The pullback of a word is the product in written order because it evaluates $f$ at the final point. Equality of endpoints through order $r$ for every starting point and both delays is equivalent to $D_u-D_v=O(\epsilon^{r+1})$, by Taylor expansion and application to the identity function. Work with formal series. Each pullback has constant term the identity and hence a formal inverse.

For equal-length $u,v$ let $P_{u,v}(z)=\sum_j([u_j=A]-[v_j=A])z^j$, starting at index zero. We call $M_r$ the minimum length per word subject to the delay test and $P(-1)\ne0$, and $N_r$ the corresponding minimum requiring $P(z)\ne0$ everywhere on the unit circle except 1.

## Background bounds and convergence

For clarity we recall the [Zhang–Cui tests](https://github.com/DelicateNorman/michelson-blind-frequencies/blob/983e561eabc39feae30b4cc9c93990d4afe93e00/proof.md) and [Cao's relaxation](https://github.com/gitchw/physics-commons-contributions/blob/a044736101f4995523c4ae7bcac2a003e2eb9548/pc91323/submission/solution.md). At zero with affine delays $b_a+x$ of different positive intercepts, the difference at the endpoints is
$$
 -\epsilon(b_A-b_B)\sum_j ([u_j=A]-[v_j=A])(1-\epsilon)^{n-1-j}.
$$
Thus the reversed response vanishes to order at least $r$ at 1. Reversal preserves this multiplicity, so $(1-z)^r$ divides $P$ over the integers and $2^r$ divides $P(-1)$. In particular $M_r\ge2^r$.

For a pair of order $r$ and length $n$, form $u f v,v f u$ with common filler $f$ and offset $b=n+|f|$. The order increases by at least one, since writing $D_u=D_v+E$ the difference becomes $E D_f D_v-D_vD_f E=O(\epsilon^{r+2})$. The response is $(1-z^b)P$. Take the least odd $b\ge n$ to double $P(-1)$. Iterating from $AB,BA$ of order one gives lengths $\lfloor 4\cdot 2^r/3\rfloor$. Also $M_{r+1}\le2M_r+1$, so $(M_r+1)/2^r$ decreases weakly to a limit. The [same-order transfer](transfer.md) proves that $N_r/2^r$ has the same limit. For this equality alone one could instead apply Cao's earlier theorem.

## An overlapping lift

Suppose an order-$r$ pair $X,Y$ has equal length $l$ and $X$ begins and ends in the same word $W$ of length $h<l$. Let
$$
 X=W R=S W.
$$
Then the positive pair
$$
 S Y,\qquad Y R
$$
has length $2l-h$, order at least $r+1$ and response $(1-z^{l-h})P_{X,Y}$.

Indeed its operator difference is
$$
 D_X D_W^{-1} D_Y-D_Y D_W^{-1}D_X
 = (D_X-D_Y)D_W^{-1}D_Y-D_YD_W^{-1}(D_X-D_Y).
$$
The order-$r+1$ terms cancel because every factor outside the difference starts with the identity. Both resulting words contain only actual forward-in-the-word letters. The formal inverse cancelled on opposite sides in the two products. For the response compare the two words with the middle word $S X=X R$. The first comparison contributes $-z^{l-h}P_{X,Y}$ and the second contributes $P_{X,Y}$. In particular, if $l-h$ is odd, this shorter lift still doubles the alternating response.

## A repeating pair of lifts

Take the following two words in order,
~~~text
ABBAABABABAAABABABABABAAABABABABABABAAABAB
BABAAABABABABABABAAABABABABABAAABABABAABBA
~~~
They have common length 42, response 32 at $-1$ and order at least five. To check the last assertion [check.py](check.py) counts every scattered binary subword of lengths one through five. All 62 counts agree. Indeed expanding the pullbacks as $D_a=1+(D_a-1)$, a particular ordered product of $k$ differences occurs with precisely its scattered subword count. Each such product starts in degree at least $k$. This suffices for arbitrary analytic delays.

The first word starts in $W=ABBA$ and the second ends in $W$. Write the current pair as $U,V$, its even length as $n$. First take
$$
 X=U A V,\qquad Y=V A U.
$$
This has odd offset $n+1$ and length $l=2n+1$. Next apply the overlapping lift to $X,Y$ with $h=4$. The new offset $2n-3$ is again odd. The result begins with $W$ in its first word and ends with $W$ in its second because $S$ and $R$ still contain those ends of $X$. Its length is even. Each cycle therefore adds two orders, quadruples the alternating response and replaces $n$ by $4n-2$.

Let $n_k$ denote the length after $k$ cycles. Then
$$
 M_{5+2k}\le n_k=\left(42-\tfrac23\right)4^k+\tfrac23.
$$
This recovers Cao's $M_7\le166$. To compare the recurrences, the intermediate pair at order $6+2k$ has length $l_k=2n_k+1$. Hence $l_0=85$ and $l_{k+1}=4l_k-7$, exactly the recurrence in Cao's addendum. The two parity classes give, for every $r\ge5$,
$$
 M_r\le\frac{31}{24}\,2^r+\frac73.
$$
The transfer estimate gives an explicit error rate at Cao's limiting bound, $N_r\le(31/24)2^r+O(\theta^r)$ for every $\theta>\sqrt{2}\,63^{1/12}$. The 42-letter pair is a seed for the relaxed problem only. Its three coefficient sums by residue class modulo three are zero (also checked by the program), so it is blind at primitive cube roots. The result does not determine whether the asymptotic factor equals one.
