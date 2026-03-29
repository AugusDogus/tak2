#!/usr/bin/env bash
#
# Dry-run test for the Ralph Loop.
# Checks all dependencies, API access, and edge cases without running opencode.
#
# Usage: ./ralph/test.sh
#
set -euo pipefail

RALPH_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_ROOT="$(cd "$RALPH_DIR/.." && pwd)"
FAIL=0
PASS=0

pass() { echo "  PASS: $1"; PASS=$((PASS + 1)); }
fail() { echo "  FAIL: $1"; FAIL=$((FAIL + 1)); }

echo "=== Ralph Loop Dry Run ==="
echo ""

# --- Dependencies ---
echo "--- Dependencies ---"

if command -v opencode &>/dev/null; then
    pass "opencode found: $(opencode --version 2>&1 | head -1)"
else
    fail "opencode not found"
fi

if command -v gh &>/dev/null; then
    pass "gh found: $(gh --version | head -1)"
else
    fail "gh not found"
fi

if command -v jq &>/dev/null; then
    pass "jq found: $(jq --version)"
else
    fail "jq not found"
fi

if command -v ninja &>/dev/null; then
    pass "ninja found: $(ninja --version)"
else
    fail "ninja not found"
fi

if command -v python3 &>/dev/null; then
    pass "python3 found: $(python3 --version)"
else
    fail "python3 not found"
fi

# --- Prompt files ---
echo ""
echo "--- Prompt files ---"

for f in PROMPT_prd.md PROMPT_plan.md PROMPT_build.md; do
    if [[ -f "$RALPH_DIR/$f" ]]; then
        # Check for template placeholders
        placeholders=$(grep -o '{{ [^}]* }}' "$RALPH_DIR/$f" 2>/dev/null | sort -u || true)
        pass "$f exists ($(wc -l < "$RALPH_DIR/$f") lines, placeholders: $(echo "$placeholders" | wc -w))"
    else
        fail "$f missing"
    fi
done

# --- GitHub auth ---
echo ""
echo "--- GitHub auth ---"

if gh auth status &>/dev/null; then
    pass "gh authenticated"
else
    fail "gh not authenticated"
fi

# --- GitHub API ---
echo ""
echo "--- GitHub API ---"

repo=$(gh repo view --json nameWithOwner -q '.nameWithOwner' 2>/dev/null || true)
if [[ -n "$repo" ]]; then
    pass "repo: $repo"
else
    fail "could not read repo"
fi

# --- Issue listing ---
echo ""
echo "--- Issue listing ---"

total_decomp=$(gh issue list --label decomp --state open --limit 1 --json number --jq 'length' 2>/dev/null || echo "ERROR")
if [[ "$total_decomp" =~ ^[0-9]+$ ]]; then
    pass "decomp issues: $total_decomp"
else
    fail "decomp issue count failed: $total_decomp"
fi

backlog=$(gh issue list --label "decomp,status:backlog" --state open --limit 1 --json number --jq 'length' 2>/dev/null || echo "ERROR")
if [[ "$backlog" =~ ^[0-9]+$ ]]; then
    pass "backlog issues: $backlog"
else
    fail "backlog count failed: $backlog"
fi

in_progress=$(gh issue list --label "decomp,status:in-progress" --state open --limit 1 --json number --jq 'length' 2>/dev/null || echo "ERROR")
if [[ "$in_progress" =~ ^[0-9]+$ ]]; then
    pass "in-progress issues: $in_progress"
else
    fail "in-progress count failed: $in_progress"
fi

in_review=$(gh issue list --label "decomp,status:in-review" --state open --limit 1 --json number --jq 'length' 2>/dev/null || echo "ERROR")
if [[ "$in_review" =~ ^[0-9]+$ ]]; then
    pass "in-review issues: $in_review"
else
    fail "in-review count failed: $in_review"
fi

# --- Issue fetch ---
echo ""
echo "--- Issue fetch ---"

issue_json=$(gh issue list --label "decomp,status:backlog" --state open --limit 1 --json number,title,body --jq '.[0]' 2>/dev/null || echo "null")
if [[ "$issue_json" == "null" || -z "$issue_json" ]]; then
    if [[ "$backlog" -gt 0 ]]; then
        fail "backlog > 0 but could not fetch issue"
    else
        pass "no backlog issues to fetch (expected)"
    fi
else
    issue_num=$(echo "$issue_json" | jq -r '.number' 2>/dev/null || echo "ERROR")
    issue_title=$(echo "$issue_json" | jq -r '.title' 2>/dev/null || echo "ERROR")
    if [[ "$issue_num" =~ ^[0-9]+$ && "$issue_title" != "ERROR" ]]; then
        pass "fetched issue #$issue_num: ${issue_title:0:60}"
    else
        fail "issue JSON parse failed"
    fi

    # Check for problematic characters in body
    issue_body=$(echo "$issue_json" | jq -r '.body' 2>/dev/null || echo "")
    if echo "$issue_body" | grep -q '{{'; then
        fail "issue body contains '{{' which will break template substitution"
    else
        pass "issue body has no template-breaking characters"
    fi
fi

# --- Git state ---
echo ""
echo "--- Git state ---"

cd "$PROJECT_ROOT"
current_branch=$(git branch --show-current 2>/dev/null || echo "ERROR")
if [[ "$current_branch" == "main" || "$current_branch" == "master" ]]; then
    pass "on main branch: $current_branch"
else
    fail "not on main branch: $current_branch"
fi

if git diff --quiet 2>/dev/null; then
    pass "working tree clean"
else
    fail "working tree has uncommitted changes"
fi

if git remote get-url origin &>/dev/null; then
    pass "remote 'origin' configured"
else
    fail "no remote 'origin'"
fi

# --- Build check (fast) ---
echo ""
echo "--- Build check (ninja -n dry run) ---"

build_dry=$(timeout 30 ninja -n 2>&1 || true)
if echo "$build_dry" | grep -q "ninja: no work"; then
    pass "ninja: nothing to build"
elif echo "$build_dry" | grep -q "ninja: error"; then
    fail "ninja dry run errored: $(echo "$build_dry" | head -3)"
else
    pass "ninja: dry run ok"
fi

# --- Label sync test ---
echo ""
echo "--- Label sync (the bug we fixed) ---"

unlabeled=$(gh issue list --label decomp --state open --limit 200 --json number,labels \
  --jq '.[] | select(.labels | map(.name) | any(startswith("status:")) | not) | .number' 2>/dev/null || true)
if [[ -z "$unlabeled" ]]; then
    pass "all decomp issues have status labels"
else
    count=$(echo "$unlabeled" | wc -w)
    fail "$count decomp issues missing status labels: $unlabeled"
fi

# --- Prompt assembly test ---
echo ""
echo "--- Prompt assembly (template substitution) ---"

if [[ -f "$RALPH_DIR/PROMPT_build.md" ]]; then
    test_template=$(<"$RALPH_DIR/PROMPT_build.md")
    test_template="${test_template//\{\{ issue\.number \}\}/999}"
    test_template="${test_template//\{\{ issue\.title \}\}/test title}"
    test_template="${test_template//\{\{ issue\.body \}\}/test body}"
    test_template="${test_template//\{\{ commands\.build \}\}/BUILD: OK}"
    test_template="${test_template//\{\{ commands\.progress \}\}/Progress: 0%}"
    test_template="${test_template//\{\{ commands\.gitlog \}\}/abc1234 init}"

    remaining_placeholders=$(echo "$test_template" | grep -o '{{ [^}]* }}' | wc -l)
    if [[ "$remaining_placeholders" -eq 0 ]]; then
        pass "all template placeholders resolved"
    else
        fail "$remaining_placeholders unresolved placeholders: $(echo "$test_template" | grep -o '{{ [^}]* }}' | sort -u)"
    fi
fi

# --- Lock file test ---
echo ""
echo "--- Lock file ---"

lock_file="$PROJECT_ROOT/.ralph-lock"
if [[ -f "$lock_file" ]]; then
    pid=$(cat "$lock_file" 2>/dev/null || echo "unknown")
    if kill -0 "$pid" 2>/dev/null; then
        fail "lock file exists and process $pid is running (another loop is active)"
    else
        fail "stale lock file (pid $pid not running, should be cleaned up)"
    fi
else
    pass "no lock file (good)"
fi

# --- Summary ---
echo ""
echo "========================================"
echo "  Results: $PASS passed, $FAIL failed"
echo "========================================"

if [[ "$FAIL" -gt 0 ]]; then
    echo "Some checks failed. Fix before running the loop."
    exit 1
else
    echo "All checks passed. Safe to run: ./ralph/loop.sh"
    exit 0
fi
