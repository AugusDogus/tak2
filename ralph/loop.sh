#!/usr/bin/env bash
#
# Ralph Loop for tak2 decompilation project.
# Full pipeline: PRD → Plan → Kanban → Build
# Each decomp is a single commit to main. No branches, no PRs.
#
# Usage:
#   ./ralph/loop.sh                    # auto: build if tasks exist, plan+build if not
#   ./ralph/loop.sh build 10           # build 10 iterations only
#   ./ralph/loop.sh plan               # PRD + plan only (create issues)
#   ./ralph/loop.sh prd                # PRD only (write specs)
#
set -euo pipefail

RALPH_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_ROOT="$(cd "$RALPH_DIR/.." && pwd)"
MODE="${1:-build}"
BUILD_ITERATIONS="${2:-50}"
LOCK_FILE="$PROJECT_ROOT/.ralph-lock"

# Prevent concurrent runs
cleanup() { rm -f "$LOCK_FILE" 2>/dev/null; }
trap cleanup EXIT

if [[ -f "$LOCK_FILE" ]]; then
    old_pid=$(cat "$LOCK_FILE" 2>/dev/null || echo "unknown")
    if kill -0 "$old_pid" 2>/dev/null; then
        echo "ERROR: Another Ralph Loop is running (pid $old_pid). Kill it first or remove $LOCK_FILE"
        exit 1
    else
        echo "Removing stale lock file (pid $old_pid)"
        rm -f "$LOCK_FILE"
    fi
fi
echo $$ > "$LOCK_FILE"

# Prompt files
PROMPT_PRD="$RALPH_DIR/PROMPT_prd.md"
PROMPT_PLAN="$RALPH_DIR/PROMPT_plan.md"
PROMPT_BUILD="$RALPH_DIR/PROMPT_build.md"

# Capture build status
get_build_status() {
    cd "$PROJECT_ROOT"
    local output
    if output=$(ninja 2>&1); then
        echo "BUILD: OK"
    else
        echo "BUILD: FAILED"
        echo ""
        echo "$output" | tail -30
    fi
}

# Capture progress
get_progress() {
    cd "$PROJECT_ROOT"
    python3 configure.py progress 2>&1 || echo "PROGRESS: unavailable"
}

# Capture recent git log
get_gitlog() {
    cd "$PROJECT_ROOT"
    git log --oneline -10 2>&1 || echo "GIT: no commits yet"
}

# Count backlog issues (ready to be worked on)
count_backlog_issues() {
    cd "$PROJECT_ROOT"
    gh issue list --label "decomp,status:backlog" --state open --limit 1 --json number --jq 'length' 2>/dev/null || echo "0"
}

# Count all open decomp issues
count_all_decomp_issues() {
    cd "$PROJECT_ROOT"
    gh issue list --label decomp --state open --limit 1 --json number --jq 'length' 2>/dev/null || echo "0"
}

# Count PRDs
count_prds() {
    local prd_dir="$PROJECT_ROOT/docs/prd"
    if [[ ! -d "$prd_dir" ]]; then
        echo "0"
        return
    fi
    find "$prd_dir" -name "*.md" 2>/dev/null | wc -l
}

# Get the next backlog issue
get_next_issue() {
    cd "$PROJECT_ROOT"
    gh issue list --label "decomp,status:backlog" --state open --limit 1 --json number,title,body --jq '.[0]' 2>/dev/null
}

# Assemble prompt
assemble_prd_prompt() {
    cat "$PROMPT_PRD"
}

assemble_plan_prompt() {
    cat "$PROMPT_PLAN"
}

assemble_build_prompt() {
    local issue_json="$1"

    local issue_number issue_title issue_body
    issue_number=$(echo "$issue_json" | jq -r '.number')
    issue_title=$(echo "$issue_json" | jq -r '.title')
    issue_body=$(echo "$issue_json" | jq -r '.body')

    local build_status progress gitlog
    build_status=$(get_build_status)
    progress=$(get_progress)
    gitlog=$(get_gitlog)

    local template
    template=$(<"$PROMPT_BUILD")

    template="${template//\{\{ issue\.number \}\}/$issue_number}"
    template="${template//\{\{ issue\.title \}\}/$issue_title}"
    template="${template//\{\{ issue\.body \}\}/$issue_body}"
    template="${template//\{\{ commands\.build \}\}/$build_status}"
    template="${template//\{\{ commands\.progress \}\}/$progress}"
    template="${template//\{\{ commands\.gitlog \}\}/$gitlog}"

    echo "$template"
}

run_prd() {
    echo ""
    echo "========================================"
    echo "  PRD STAGE"
    echo "========================================"
    echo ""

    prompt=$(assemble_prd_prompt)
    echo "Running opencode (PRD generation)..."
    opencode run "$prompt" --title "ralph-prd" --dir "$PROJECT_ROOT"

    echo ""
    echo "=== PRD stage complete ==="
    echo "PRD files: $(count_prds)"
}

run_plan() {
    echo ""
    echo "========================================"
    echo "  PLANNING STAGE"
    echo "========================================"
    echo ""

    prompt=$(assemble_plan_prompt)
    echo "Running opencode (planning)..."
    opencode run "$prompt" --title "ralph-plan" --dir "$PROJECT_ROOT"

    echo ""
    echo "=== Planning complete ==="
    echo "Open decomp issues: $(count_all_decomp_issues)"
    echo "Backlog issues: $(count_backlog_issues)"
}

run_build() {
    local max_iterations="${1:-50}"
    echo ""
    echo "========================================"
    echo "  BUILDING STAGE ($max_iterations max iterations)"
    echo "========================================"
    echo ""

    # Make sure we're on main
    cd "$PROJECT_ROOT"
    git checkout main 2>/dev/null || git checkout master 2>/dev/null || true
    git pull --ff-only 2>/dev/null || true

    # Auto-add backlog label to decomp issues missing a status (with timeout)
    echo "Ensuring all decomp issues have status labels..."
    unlabeled=$(gh issue list --label decomp --state open --limit 200 --json number,labels \
      --jq '.[] | select(.labels | map(.name) | any(startswith("status:")) | not) | .number' 2>/dev/null || true)
    if [[ -n "$unlabeled" ]]; then
        for issue_num in $unlabeled; do
            echo "  Adding backlog label to #$issue_num"
            gh issue edit "$issue_num" --add-label "status:backlog" 2>/dev/null || true
        done
    else
        echo "  All issues already have status labels."
    fi

    for i in $(seq 1 "$max_iterations"); do
        local remaining
        remaining=$(count_backlog_issues)
        if [[ "$remaining" -eq 0 ]]; then
            echo "No backlog issues remaining. Done!"
            break
        fi

        local issue_json
        issue_json=$(get_next_issue)
        if [[ -z "$issue_json" || "$issue_json" == "null" ]]; then
            echo "Could not fetch next issue. Stopping."
            break
        fi

        local issue_number issue_title
        issue_number=$(echo "$issue_json" | jq -r '.number')
        issue_title=$(echo "$issue_json" | jq -r '.title')

        echo "--- Build iteration $i/$max_iterations ($remaining backlog issues) ---"
        echo "Working on: #$issue_number - $issue_title"

        prompt=$(assemble_build_prompt "$issue_json")

        echo "Running opencode (building)..."
        opencode run "$prompt" --title "ralph-build-$i-$issue_number" --dir "$PROJECT_ROOT"

        # Make sure we're back on main
        cd "$PROJECT_ROOT"
        git checkout main 2>/dev/null || git checkout master 2>/dev/null || true

        remaining_after=$(count_backlog_issues)
        processed=$((remaining - remaining_after))
        echo "Iteration $i complete. Issues processed: $processed"
        echo ""
    done
    echo "=== Building complete ==="
    echo "Remaining backlog: $(count_backlog_issues)"
    echo "In progress: $(cd "$PROJECT_ROOT" && gh issue list --label "decomp,status:in-progress" --state open --limit 1 --json number --jq 'length' 2>/dev/null || echo 0)"
}

echo "=== Ralph Loop ==="
echo "Pipeline: PRD → Plan → Kanban → Build (commits to main)"
echo "Project root: $PROJECT_ROOT"
echo "Board: https://github.com/users/AugusDogus/projects/3"
echo ""

case "$MODE" in
    prd)
        echo "Mode: PRD only"
        run_prd
        ;;
    plan)
        echo "Mode: Plan (PRD + create issues)"
        run_prd
        run_plan
        ;;
    build)
        echo "Mode: Build only"
        run_build "$BUILD_ITERATIONS"
        ;;
    all)
        echo "Mode: Full pipeline"
        run_prd
        run_plan
        run_build "$BUILD_ITERATIONS"
        ;;
    auto|"")
        backlog=$(count_backlog_issues)
        if [[ "$backlog" -gt 0 ]]; then
            echo "Mode: Auto (found $backlog backlog issues, building)"
            run_build "$BUILD_ITERATIONS"
        else
            echo "Mode: Auto (no backlog issues, planning then building)"
            run_prd
            run_plan
            run_build "$BUILD_ITERATIONS"
        fi
        ;;
    *)
        echo "Unknown mode: $MODE"
        echo "Usage: $0 [auto|build|plan|prd|all] [iterations]"
        echo ""
        echo "  auto   - Build if tasks exist, plan+build if not (default)"
        echo "  build  - Build only"
        echo "  plan   - PRD + create issues"
        echo "  prd    - PRD only"
        echo "  all    - Full pipeline regardless"
        exit 1
        ;;
esac

echo ""
echo "=== Pipeline Summary ==="
echo "PRD files: $(count_prds)"
echo "Open decomp issues: $(count_all_decomp_issues)"
echo "  Backlog: $(count_backlog_issues)"
