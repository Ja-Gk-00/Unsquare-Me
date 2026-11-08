# Quality gates and common tasks.  `make check` runs everything CI should run.
PY      ?= .venv/bin/python
STORE   ?= /media/jan/Expansion/dedup.db

.PHONY: install native lint format typecheck test test-fast sanitize check bench clean

install:
	uv sync

native:
	$(PY) -m dedupgraph.cli build-native --force

lint:
	$(PY) -m ruff check src tests
	$(PY) -m ruff format --check src tests

format:
	$(PY) -m ruff format src tests
	$(PY) -m ruff check --fix src tests

typecheck:
	$(PY) -m mypy

test:
	$(PY) -m pytest

test-fast:
	$(PY) -m pytest -m "not slow"

sanitize:
	$(PY) -m pytest -m slow tests/test_sanitizers.py

check: lint typecheck test

bench:
	$(PY) -m dedupgraph.cli bench --n 30

clean:
	rm -rf .pytest_cache .mypy_cache .ruff_cache .hypothesis
