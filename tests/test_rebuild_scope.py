"""scripts/rebuild_scope.py: which changes may skip the matched-set rebuild."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'scripts'))

import rebuild_scope  # noqa: E402


def test_documentation_alone_skips_the_rebuild():
    assert rebuild_scope.classify([
        'README.md',
        'op/README.md',
        'harness/prompts/build.md',
        'docs/DESIGN.md',
        'docs/images/tree.svg',
        '.claude/settings.json',
        '.github/pull_request_template.md',
        '.github/CODEOWNERS',
        '.github/hotspots.txt',
        'LICENSE',
        'LICENSE.txt',
    ]) == 'skip'


def test_images_and_progress_output_alone_skip_the_rebuild():
    assert rebuild_scope.classify([
        'analysis/results/progress/op/PROGRESS.md',
        'analysis/results/progress/op/progress.json',
        'analysis/results/progress/op/badge-exact.svg',
        'analysis/results/progress/op/treemap.svg',
        'analysis/results/progress/eaw/progress.json',
        'docs/images/frame.png',
        'op/notes/menu.jpg',
        'screens/loop.gif',
    ]) == 'skip'


def test_the_chart_script_and_its_tests_alone_skip_the_rebuild():
    assert rebuild_scope.classify([
        'tools/progress_chart.py',
        'tests/test_progress_chart.py',
        'README.md',
        'analysis/results/progress/op/treemap.svg',
    ]) == 'skip'


def test_workflows_and_their_tests_alone_skip_the_rebuild():
    assert rebuild_scope.classify([
        '.github/workflows/check.yml',
        '.github/workflows/pull-request.yml',
        '.github/ISSUE_TEMPLATE/claim.yml',
        '.github/scripts/checkHotspots.sh',
        'tests/test_workflow_pins.py',
        'tests/test_contributor_workflows.py',
    ]) == 'skip'


def test_a_workflow_beside_code_or_the_compiler_setup_keeps_the_rebuild():
    for path in ('op/Tiger/tsay.cpp', '.github/actions/setup/action.yml', 'scripts/check.sh',
                 'harness/lib/verify.py', 'toolchain/fetch-native.sh'):
        assert rebuild_scope.classify(['.github/workflows/check.yml', path]) == 'rebuild', path


def test_any_source_tool_or_result_change_keeps_the_rebuild():
    for path in (
        'op/Common/DynamicAllocator.cpp',
        'op/manifest.tsv',
        'harness/units.json',
        'harness/lib/verify.py',
        'toolchain/Dockerfile',
        'tools/manifest.py',
        'analysis/results/matched_set.json',
        'analysis/results/boundary_errors.tsv',
        'analysis/results/progress.json',
        'analysis/results/progress/op/eh_funclet_parents.tsv',
        'scripts/progress.py',
        'scripts/rebuild_scope.py',
        'ghidra/exports/functions.csv',
        'scripts/check.sh',
        'tests/test_manifest.py',
        '.github/actions/setup/action.yml',
        '.githooks/pre-push',
        'pytest.ini',
        'op/LICENSE',
    ):
        assert rebuild_scope.classify(['README.md', path]) == 'rebuild', path


def test_no_change_keeps_the_rebuild():
    assert rebuild_scope.classify([]) == 'rebuild'
    assert rebuild_scope.classify(['']) == 'rebuild'
