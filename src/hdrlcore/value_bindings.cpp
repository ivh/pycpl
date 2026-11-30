// This file is part of the PyHDRL Python language bindings
// Copyright (C) 2023-2026 European Southern Observatory
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.

#include "hdrlcore/value_bindings.hpp"

#include <pybind11/pytypes.h>

void
bind_value(py::module& m)
{
  py::object value_type =
      py::module_::import("collections").attr("namedtuple")(
          "Value", "data error invalid");
  // Publish the type under an importable module name so pickle can resolve it.
  value_type.attr("__module__") = m.attr("__name__");
  m.attr("Value") = value_type;
}
