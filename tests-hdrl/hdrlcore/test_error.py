# This file is part of the PyHDRL Python language bindings
# Copyright (C) 2023-2026 European Southern Observatory
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <http://www.gnu.org/licenses/>.

import pickle

import pytest
from hdrl import core as hdrlcore


@pytest.mark.parametrize("protocol", range(2, pickle.HIGHEST_PROTOCOL + 1))
def test_error_frame_pickle_round_trip(protocol):
    error = hdrlcore.IllegalInputError("validate_input", "input.cpp", 42, "Invalid input")
    frame = error.trace[0]

    restored = pickle.loads(pickle.dumps(frame, protocol=protocol))

    assert isinstance(restored, hdrlcore.ErrorFrame)
    assert restored.code == frame.code
    assert restored.function == frame.function
    assert restored.file == frame.file
    assert restored.line == frame.line
    assert restored.message == frame.message
    assert restored == frame
    assert str(restored) == str(frame)
    assert repr(restored) == repr(frame)
    assert f"function={frame.function!r} code={frame.code} " in repr(restored)
    assert restored.error_class() is frame.error_class()


@pytest.mark.parametrize("protocol", range(2, pickle.HIGHEST_PROTOCOL + 1))
def test_error_chain_pickle_round_trip(protocol):
    cause = hdrlcore.FileIOError("read_input", "reader.cpp", 17, "Cannot read input")
    context = hdrlcore.IllegalInputError("validate_input", "input.cpp", 42, "Invalid input")
    error = hdrlcore.IllegalInputError([cause, context])

    with pytest.raises(hdrlcore.Error) as caught:
        raise error

    restored = pickle.loads(pickle.dumps(caught.value, protocol=protocol))

    assert type(restored) is type(error)
    assert restored.trace == error.trace
    assert len(restored.trace) == 2
    for actual, expected in zip(restored.trace, error.trace, strict=True):
        assert actual.code == expected.code
        assert actual.function == expected.function
        assert actual.file == expected.file
        assert actual.line == expected.line
        assert actual.message == expected.message
        assert repr(actual) == repr(expected)
        assert f"function={expected.function!r} code={expected.code} " in repr(actual)
    assert restored.code == error.code
    assert restored.function == error.function
    assert restored.file == error.file
    assert restored.line == error.line
    assert restored.message == error.message
    assert str(restored) == str(error)
