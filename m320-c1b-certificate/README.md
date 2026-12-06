# M320 — exact two-cell refinement of Feng's C1b witness

**Author and contact:** Filip Majchrzak — SAPIO MORFEUSZ 320, [fmajchrzak@gmail.com](mailto:fmajchrzak@gmail.com).

This is a derivative construction, not a result obtained from scratch. Credit: Kairui Feng (5 December 2026), himself refining J. P. Samar's construction. The original source is pinned in PATCH.json. Use the specified 0-based index changes; the full new vector is defined unambiguously by that source and patch.

For integer heights q, denominator D=10^18 and N=2408448, let C(k)=sum over valid i of q[i](D-q[i+k]). The continuum overlap equals 2 max C(k)/(ND^2), since the overlap interpolates linearly between consecutive grid shifts. The retrieved source had exact mass ND/2. All original correlations were computed using a carry-free base 2^144 integer product (N D^2 < 2^144); the unique maximum T and second maximum U are in PATCH.json. The maximum at k=780144 was also directly summed. Move t=1896385 units from donor i=1571695 to receiver j=1975264. Both new heights satisfy the box constraints and the total mass is unchanged.

For the given shift k, the gradient at cell u is G(u,k) = (D-q[u+k] if valid else 0) - (q[u-k] if valid else 0). The exact update is t(G(j,k)-G(i,k)) plus -2t^2 for k=0, +t^2 for k=±(j-i), and zero otherwise. At k=780144 the quadratic term vanishes and G(i,k)-G(j,k)=1943419162796924816. The maximum decreases by 3685470949040646267190160 integer units. For every other lag, the update is at most 2Dt+t^2. The exact gap T-U=7585543363357438921037120 exceeds 2Dt+t^2 plus the decrease by 107302414313196377778735. Therefore the same lag is still uniquely maximal. A full exact sparse-update scan of all 4816895 lags independently confirms the inequality.

Exact new bound: 2332740727817952721568613758445812309/6125000000000000000000000000000000000 = 0.380855629031502485154059389134010172897959...; rounding upward to 18 digits after the decimal: 0.380855629031502486. Improvement over Feng's exact bound: 3.06045299632015826556368250425170068e-18.

## Replay
Download the pinned gzip in PATCH.json. Run `python verify.py /path/to/c1b_n2408448_lp_auto8.i64le.gz` with a C compiler and GMP/zlib development libraries. This checks the published source SHA-256, bounds, mass, original and modified maxima by two complete exact GMP products, and re-sums their maximizing lags directly. It shares no code with the JavaScript search. The C program's synthetic self-test was executed locally; the full C replay awaits access to the gzip in a local runtime. The live search retrieved the gzip through GitHub and computed all correlations in JavaScript; direct transfer of the gzip to the container was blocked. No external peer verification or submission has occurred.

Source register: https://teorth.github.io/optimizationproblems/constants/1b.html (accessed 2026-12-06). The 5 December Feng result was marked pending independent verification. No assertion of world priority beyond the record inspected; no claim that M320 increases general model intelligence.
