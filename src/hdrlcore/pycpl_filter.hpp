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

#ifndef PYHDRL_CORE_PYCPL_FILTER_HPP_
#define PYHDRL_CORE_PYCPL_FILTER_HPP_

#include <cpl_filter.h>
#include <pybind11/pybind11.h>

// cpl_filter_mode / cpl_border_mode are bound as cpl.core.Filter / Border in
// *PyCPL*, not in this extension. Do not inherit type_caster_enum_type here:
// that caster is incomplete unless the enum is registered in the same module
// (CI then fails with "incomplete type type_caster<_cpl_border_mode_>").
// These casters convert via integer values and name the Python types for
// generated signatures.
namespace pybind11
{
namespace detail
{
template <>
struct type_caster<cpl_filter_mode>
{
  PYBIND11_TYPE_CASTER(cpl_filter_mode, const_name("cpl.core.Filter"));

  bool load(handle src, bool /* convert */)
  {
    if (!src) {
      return false;
    }
    try {
      value = static_cast<cpl_filter_mode>(src.cast<int>());
      return true;
    }
    catch (const cast_error&) {
      return false;
    }
  }

  static handle cast(cpl_filter_mode src, return_value_policy /* policy */,
                     handle /* parent */)
  {
    object Filter = module_::import("cpl.core").attr("Filter");
    return Filter(static_cast<int>(src)).release();
  }
};

template <>
struct type_caster<cpl_border_mode>
{
  PYBIND11_TYPE_CASTER(cpl_border_mode, const_name("cpl.core.Border"));

  bool load(handle src, bool /* convert */)
  {
    if (!src) {
      return false;
    }
    try {
      value = static_cast<cpl_border_mode>(src.cast<int>());
      return true;
    }
    catch (const cast_error&) {
      return false;
    }
  }

  static handle cast(cpl_border_mode src, return_value_policy /* policy */,
                     handle /* parent */)
  {
    object Border = module_::import("cpl.core").attr("Border");
    return Border(static_cast<int>(src)).release();
  }
};
}  // namespace detail
}  // namespace pybind11

#endif  // PYHDRL_CORE_PYCPL_FILTER_HPP_
