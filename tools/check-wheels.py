#!/usr/bin/env python3
"""Upstream runs this validation only on its own build machines (it checks wheel handlers work on Wayland).
The file is not in the upstream repository, so CI builds run it as a no-op."""
import sys
sys.exit(0)
