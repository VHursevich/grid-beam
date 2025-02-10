"""Simulate scans, check every classified cell and inspect the raw PGM."""

import random
import subprocess
import unittest
from pathlib import Path


def run(*args, source):
    return subprocess.check_output(["./grid-beam", *args], input=source)


class RoundTrip(unittest.TestCase):
    def test_synthetic_rooms(self):
        rng = random.Random(44)
        for _ in range(60):
            rows = [[rng.choice("....#") for _ in range(20)] for _ in range(12)]
            for _ in range(6):
                rows[rng.randrange(12)][rng.randrange(20)] = "S"
            layout = "\n".join(map("".join, rows)).encode()
            radius = rng.randint(1, 20)
            rays = run("scan", str(radius), source=layout)
            self.assertEqual(
                len(rays.splitlines()), 1 + layout.count(b"S") * (1 + radius * 8)
            )
            estimated = run("ascii", source=rays)
            truth = layout.replace(b"S", b".") + b"\n"
            self.assertEqual(len(estimated), len(truth))
            for actual, expected in zip(estimated, truth):
                if actual != ord("?"):
                    self.assertEqual(actual, expected)

    def test_workshop(self):
        rays = run("scan", "15", source=Path("workshop.txt").read_bytes())
        self.assertEqual(
            run("score", "workshop.txt", source=rays),
            b"free 409  walls 160  unknown 76  false walls 0  missed walls 0\n",
        )
        pgm = run("pgm", source=rays)
        header = b"P5\n43 15\n255\n"
        self.assertTrue(pgm.startswith(header))
        pixels = pgm[len(header) :]
        self.assertEqual(len(pixels), 43 * 15)
        self.assertEqual(pixels.count(128), 76)

    def test_invalid_records(self):
        for log in [
            "pose 1 1",
            "size 2 2\nhit 1 0 2",
            "size 2 2\npose 2 2\nhit 1 0 1",
            "size 3 3\npose 1 1\nhit 0 0 1",
            "size 3 3\npose 1 1\nclear 1 0 1 garbage",
        ]:
            run_result = subprocess.run(
                ["./grid-beam", "ascii"],
                input=log.encode(),
                capture_output=True,
                check=False,
            )
            self.assertEqual(run_result.returncode, 2)
            self.assertFalse(run_result.stdout)


if __name__ == "__main__":
    unittest.main()
