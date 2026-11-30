// This file is part of PyCPL the ESO CPL Python language bindings
// Copyright (C) 2020-2026 European Southern Observatory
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

#ifndef PYCPL_TYPE_CONVERSION_UTILS_HPP
#define PYCPL_TYPE_CONVERSION_UTILS_HPP

// Keep pybind11.h the first include, see pybind11 documentation for details:
// https://pybind11.readthedocs.io/en/stable/basics.html#header-and-namespace-conventions
#include <pybind11/pybind11.h>

#include <functional>

namespace pybind11
{
namespace detail
{

// Helper function for the type conversion from NumPy data types to C++
// types. NumPy scalars expose a member item() returning a Python builtin
// of the same value. The functional load_again can then be used the
// handle member (Python to C++ conversion) of a custom type_caster again
// on the Python builtin returned by item()

inline bool
load_numpy_item(handle src, bool convert,
                const std::function<bool(handle, bool)>& load_again)
{
  if (!convert) {
    return false;
  }
  // Numpy scalars expose item() returning a Python builtin of the same value.
  if (!hasattr(src, "item") || !hasattr(src, "dtype")) {
    return false;
  }
  object item = reinterpret_borrow<object>(src).attr("item")();
  if (item.is(src)) {
    return false;
  }
  return load_again(item, convert);
}

}  // namespace detail
}  // namespace pybind11

#endif  // PYCPL_TYPE_CONVERSION_UTILS_HPP
