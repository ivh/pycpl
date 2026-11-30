# This file is part of PyCPL the ESO CPL Python language bindings
# Copyright (C) 2020-2026 European Southern Observatory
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

import subprocess
import sys


def test_import_survives_interpreter_shutdown():
    """Importing cpl must not abort while the interpreter is finalizing.

    Python 3.15 with a pybind11 3.1 debug build raises
    pybind11::handle::dec_ref() PyGILState_Check() failure on the way out
    if a cached type object is destroyed after Py_FinalizeEx (PIPE-13187).
    """
    subprocess.run([sys.executable, "-c", "import cpl"], check=True)


def test_numpy_dtype_cache_survives_interpreter_shutdown():
    """Using a NumPy dtype must not leave a thread-local py::object behind."""
    command = (
        "from cpl import core as cplcore; "
        "table = cplcore.Table.empty(5); "
        "table['ints'] = [1, 2, 3, 4, 5]"
    )
    subprocess.run([sys.executable, "-c", command], check=True)
