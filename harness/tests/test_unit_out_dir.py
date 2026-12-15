"""compile_unit's build folder stays short for long unit names (MAX_PATH under wibo)."""
import os

from harness.lib import source


LONG = 'op/unsorted/nStoredProcedureArguments__tRequestEmpireStatus__tRequestEmpireStatusResponse.cpp'


def test_long_name_is_cut_to_the_prefix():
    out = source.unit_out_dir('/b', LONG)
    name = os.path.basename(out)
    assert name.startswith('nStoredProcedureArgument-')
    assert len(name) == 24 + 1 + 12


def test_short_name_is_kept_whole():
    out = source.unit_out_dir('/b', 'op/unsorted/fn_00427382.cpp')
    assert os.path.basename(out).startswith('fn_00427382-')


def test_units_with_the_same_prefix_get_different_folders():
    a = source.unit_out_dir('/b', 'op/unsorted/nStoredProcedureArguments__tRequestEmpireStatus__tRequestEmpireStatusResponse.cpp')
    b = source.unit_out_dir('/b', 'op/unsorted/nStoredProcedureArguments__tRequestEmpireStatus.cpp')
    assert a != b


def test_listing_path_fits_where_the_full_name_did_not():
    root = '/' + 'a' * 119  # a 120-character build root
    out = source.unit_out_dir(root, LONG)
    listing = os.path.join(out, 'nStoredProcedureArguments__tRequestEmpireStatus__tRequestEmpireStatusResponse.asm')
    assert len(listing) == 240  # 293 with the full name in the folder
