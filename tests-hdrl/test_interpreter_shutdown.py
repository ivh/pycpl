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

import subprocess
import sys


def test_import_survives_interpreter_shutdown():
    """Importing hdrl must not abort while the interpreter is finalizing.

    Python 3.15 with a pybind11 3.1 debug build raises
    pybind11::handle::dec_ref() PyGILState_Check() failure on the way out
    if a cached type object is destroyed after Py_FinalizeEx (PIPE-13187).
    """
    subprocess.run([sys.executable, "-c", "import hdrl"], check=True)
