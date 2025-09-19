"""
stats.py — Object-oriented implementation in Python

Run:
    python3 stats.py 1 2 2 3 5 5 5 8

Notes:
  - Encapsulates behavior in a StatisticsCalculator class.
  - Median computed on a sorted copy; mode returns all values with max frequency.
"""

from __future__ import annotations
import sys
from collections import Counter
from typing import List, Dict


class StatisticsCalculator:
    """Encapsulates data and methods for computing mean/median/mode(s)."""

    def __init__(self, values: List[int]) -> None:
        if not values:
            raise ValueError("values must not be empty")
        self._values = list(values)  # keep a private copy

    def mean(self) -> float:
        total = sum(self._values)
        return total / float(len(self._values))

    def median(self) -> float:
        arr = sorted(self._values)
        n = len(arr)
        mid = n // 2
        if n % 2 == 1:
            return float(arr[mid])
        return (arr[mid - 1] + arr[mid]) / 2.0

    def modes(self) -> List[int]:
        counts = Counter(self._values)
        max_freq = max(counts.values())
        return sorted([v for v, c in counts.items() if c == max_freq])

    def calculate_all(self) -> Dict[str, object]:
        return {
            "count": len(self._values),
            "mean": self.mean(),
            "median": self.median(),
            "modes": self.modes(),
        }


def parse_args(argv: List[str]) -> List[int]:
    if len(argv) <= 1:
        # provide a friendly sample if nothing is passed
        return [1, 2, 2, 3, 5, 5, 5, 8]
    try:
        return [int(x) for x in argv[1:]]
    except ValueError as e:
        raise SystemExit(f"invalid integer in arguments: {e}") from e


if __name__ == "__main__":
    nums = parse_args(sys.argv)
    calc = StatisticsCalculator(nums)
    result = calc.calculate_all()
    print(f"count: {result['count']}")
    print(f"mean : {result['mean']:.6f}")
    print(f"median: {result['median']:.6f}")
    print(f"mode(s) [{len(result['modes'])}]: {' '.join(map(str, result['modes']))}")
