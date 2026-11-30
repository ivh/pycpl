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

#ifndef PYCPL_IMAGE_PIXEL_CONVERSION_HPP
#define PYCPL_IMAGE_PIXEL_CONVERSION_HPP

// Keep pybind11.h the first include, see pybind11 documentation for details:
// https://pybind11.readthedocs.io/en/stable/basics.html#header-and-namespace-conventions
#include <pybind11/pybind11.h>

#include <variant>

#include <pybind11/complex.h>
#include <pybind11/stl.h>

#include "cplcore/image.hpp"
#include "type_conversion_utils.hpp"

namespace py = pybind11;

namespace pybind11
{
namespace detail
{

using cpl::core::pixel_value;

/*
 * pybind11's std::variant caster picks the first alternative that matches,
 * including after implicit conversions. From pybind11 3.1 the float/complex
 * casters accept integers in the no-convert pass (PR #5879), so a Python int
 * lands in double or complex when those alternatives are declared first.
 *
 * This caster dispatches on the Python type instead, matching the resolution
 * pybind11 3.0 produced for PyCPL (PIPE-13067). True is a subclass of int, so
 * bool is always checked first.
 */

template <>
struct type_caster<pixel_value>
{
  PYBIND11_TYPE_CASTER(pixel_value, const_name("int | float | complex"));

  bool load(handle src, bool convert)
  {
    if (!src || src.is_none()) {
      return false;
    }
    // Prefer using the Python C API type checks here for consistency with
    // other type casters, although using py::isinstance<T>() would be
    // equivalent because only numerical data types are involved here
    // (see property_value_conversion.hpp for issues with strings).

    // PyBool_Check must precede PyLong_Check: bool is a subclass of int.
    if (PyBool_Check(src.ptr()) || PyLong_Check(src.ptr())) {
      value = src.cast<int>();
      return true;
    }
    if (PyFloat_Check(src.ptr())) {
      value = src.cast<double>();
      return true;
    }
    if (PyComplex_Check(src.ptr())) {
      value = src.cast<std::complex<double>>();
      return true;
    }
    return load_numpy_item(src, convert, [this](handle item, bool conv) {
      return this->load(item, conv);
    });
  }

  static handle
  cast(const pixel_value& src, return_value_policy policy, handle parent)
  {
    return std::visit(
        [&](const auto& v) { return py::cast(v, policy, parent).release(); },
        src);
  }
};

}  // namespace detail
}  // namespace pybind11

#endif  // PYCPL_IMAGE_PIXEL_CONVERSION_HPP
