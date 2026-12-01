module;

#include "kernel/common.hpp"

export module twinning.kernel.utility.trait.object;
import twinning.kernel.utility.builtin;
import twinning.kernel.utility.trait.base;
import twinning.kernel.utility.trait.category;

export namespace Twinning::Kernel::Trait {

	#pragma region concept

	template <typename TDerived, typename TBase>
	concept IsDerivedFrom =
		CategoryConstraint<IsPureInstance<TDerived> && IsPureInstance<TBase>>
		&& (std::is_base_of_v<TBase, TDerived> && std::is_convertible_v<TDerived &, TBase &>)
		;

	// ----------------

	template <typename TIt, typename ... TArgument>
	concept IsConstructible =
		CategoryConstraint<IsPureInstance<TIt> && IsValid<TArgument ...>>
		&& (std::is_constructible_v<TIt, TArgument ...>)
		;

	template <typename TIt>
	concept IsDefaultConstructible =
		CategoryConstraint<IsPureInstance<TIt>>
		&& (std::is_default_constructible_v<TIt>)
		;

	template <typename TIt>
	concept IsCopyConstructible =
		CategoryConstraint<IsPureInstance<TIt>>
		&& (std::is_copy_constructible_v<TIt>)
		;

	template <typename TIt>
	concept IsMoveConstructible =
		CategoryConstraint<IsPureInstance<TIt>>
		&& (std::is_move_constructible_v<TIt>)
		;

	// ----------------

	template <typename TIt>
	concept IsDestructible =
		CategoryConstraint<IsPureInstance<TIt>>
		&& (std::is_destructible_v<TIt>)
		;

	// ----------------

	template <typename TTo, typename TFrom>
	concept IsAssignable =
		CategoryConstraint<IsValid<TTo> && IsValid<TFrom>>
		&& (std::is_assignable_v<TTo, TFrom>)
		;

	template <typename TIt>
	concept IsCopyAssignable =
		CategoryConstraint<IsPureInstance<TIt>>
		&& (std::is_copy_assignable_v<TIt>)
		;

	template <typename TIt>
	concept IsMoveAssignable =
		CategoryConstraint<IsPureInstance<TIt>>
		&& (std::is_move_assignable_v<TIt>)
		;

	// ----------------

	template <typename TFrom, typename TTo>
	concept IsConvertible =
		CategoryConstraint<IsValid<TFrom> && IsValid<TTo>>
		&& (std::is_convertible_v<TFrom, TTo>)
		;

	#pragma endregion

	#pragma region utility

	template <typename TBase, typename TDerived> requires
		CategoryConstraint<IsPureInstance<TBase> && IsPureInstance<TDerived>>
		&& (IsDerivedFrom<TDerived, TBase>)
	inline constexpr auto up_cast(
		TDerived & it
	) -> TBase & {
		return static_cast<TBase &>(it);
	}

	template <typename TBase, typename TDerived> requires
		CategoryConstraint<IsPureInstance<TBase> && IsPureInstance<TDerived>>
		&& (IsDerivedFrom<TDerived, TBase>)
	inline constexpr auto up_cast(
		TDerived const & it
	) -> TBase const & {
		return static_cast<TBase const &>(it);
	}

	template <typename TBase, typename TDerived> requires
		CategoryConstraint<IsPureInstance<TBase> && IsPureInstance<TDerived>>
		&& (IsDerivedFrom<TDerived, TBase>)
	inline constexpr auto up_cast(
		TDerived && it
	) -> TBase && {
		return static_cast<TBase &&>(it);
	}

	// ----------------

	template <typename TDerived, typename TBase> requires
		CategoryConstraint<IsPureInstance<TDerived> && IsPureInstance<TBase>>
		&& (IsDerivedFrom<TDerived, TBase>)
	inline constexpr auto down_cast(
		TBase & it
	) -> TDerived & {
		return static_cast<TDerived &>(it);
	}

	template <typename TDerived, typename TBase> requires
		CategoryConstraint<IsPureInstance<TDerived> && IsPureInstance<TBase>>
		&& (IsDerivedFrom<TDerived, TBase>)
	inline constexpr auto down_cast(
		TBase const & it
	) -> TDerived const & {
		return static_cast<TDerived const &>(it);
	}

	template <typename TDerived, typename TBase> requires
		CategoryConstraint<IsPureInstance<TDerived> && IsPureInstance<TBase>>
		&& (IsDerivedFrom<TDerived, TBase>)
	inline constexpr auto down_cast(
		TBase && it
	) -> TDerived && {
		return static_cast<TDerived &&>(it);
	}

	// ----------------

	template <typename TIt, typename ... TArgument> requires
		CategoryConstraint<IsPureInstance<TIt> && IsValid<TArgument ...>>
		&& (IsConstructible<TIt, TArgument && ...>)
	inline constexpr auto construct_instance(
		TIt &            it,
		TArgument && ... argument
	) -> Void {
		new(&as_variable(it)) TIt{as_forward<TArgument>(argument) ...};
		return;
	}

	template <typename TIt> requires
		CategoryConstraint<IsPureInstance<TIt>>
		&& (IsDestructible<TIt>)
	inline constexpr auto destruct_instance(
		TIt & it
	) -> Void {
		it.~TIt();
		return;
	}

	template <typename TIt, typename ... TArgument> requires
		CategoryConstraint<IsPureInstance<TIt> && IsValid<TArgument ...>>
		&& (IsConstructible<TIt, TArgument && ...>)
		&& (IsDestructible<TIt>)
	inline constexpr auto restruct_instance(
		TIt &            it,
		TArgument && ... argument
	) -> Void {
		destruct_instance(it);
		construct_instance(it, as_forward<TArgument>(argument) ...);
		return;
	}

	// ----------------

	template <typename TIt> requires
		CategoryConstraint<IsPureInstance<TIt>>
	inline constexpr auto swap_instance(
		TIt & thix,
		TIt & that
	) -> Void {
		std::swap(thix, that);
		return;
	}

	template <typename TThis, typename TThat> requires
		CategoryConstraint<IsValid<TThis> && IsValid<TThat>>
	inline constexpr auto is_same_reference(
		TThis && thix,
		TThat && that
	) -> ZBoolean {
		return &thix == &that;
	}

	#pragma endregion

}
