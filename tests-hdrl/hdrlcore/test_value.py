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
from concurrent.futures import ProcessPoolExecutor

from hdrl import core as hdrlcore


def get_mean_from_worker(_):
    img = hdrlcore.Image.zeros(2, 2)
    img.add_scalar((1.0, 1.0))
    return img.get_mean()


class TestValue:
    def test_is_exported_from_core_module(self):
        value = hdrlcore.Value(1.5, 0.25, False)

        assert hdrlcore.Value.__module__ == "hdrl.core"
        assert value._fields == ("data", "error", "invalid")
        assert value.data == 1.5
        assert value.error == 0.25
        assert value.invalid is False

    def test_is_picklable(self):
        value = hdrlcore.Value(None, None, True)

        restored = pickle.loads(pickle.dumps(value))

        assert type(restored) is hdrlcore.Value
        assert restored == value

    def test_statistic_value_round_trips_through_process_pool(self):
        with ProcessPoolExecutor(max_workers=1) as executor:
            value = next(executor.map(get_mean_from_worker, [None]))

        assert type(value) is hdrlcore.Value
        assert value == hdrlcore.Value(1.0, 0.5, False)
