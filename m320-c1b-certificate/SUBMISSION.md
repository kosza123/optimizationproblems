# Proposed C1b submission — 6 December 2026

**Filip Majchrzak / SAPIO MORFEUSZ 320 (prepared with OpenAI ChatGPT assistance).** Candidate upper bound, not independently accepted. Human review of all claims and references is required before submission.

## Proposed upper bound

$C_{1b} \leq 0.380855629031502486$ (rounded upward to 18 decimal places), a derivative of Kairui Feng's 5 December 2026 witness. Exact rational bound:

`2332740727817952721568613758445812309/6125000000000000000000000000000000000`.

## Reproduction

Use Feng's pinned source and the two zero-based cell changes in `PATCH.json`. See `README.md` for the mathematical argument. The Python launcher verifies the original source digest and runs the separate C/GMP verifier. The original search reported a complete exact correlation scan; the independent C checker passed its synthetic test but its full source replay has not yet been run. Third-party verification is pending.

Source: https://teorth.github.io/optimizationproblems/constants/1b.html (Feng2026b). Contribution requirements: https://github.com/teorth/optimizationproblems/blob/main/CONTRIBUTING.md.

## Before opening the pull request

1. Review all references and mathematical claims personally, including the full verifier output where possible.
2. Publish the four reproduction files separately from the private Graal workshop, with a permanent public URL.
3. Fork https://github.com/teorth/optimizationproblems and update `constants/1b.md` (append row, reference and AI disclosure) and `README.md` (best bound and Recent progress; do not overwrite a better concurrent result). Keep the unverified asterisk and run `python scripts/check_pages.py`.
4. Open a pull request, acknowledging any overlapping open requests and the current verification limitations.
