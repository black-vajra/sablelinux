#!/usr/bin/env python3

"""Journal-controlled synchronization transactions."""

from sync_transfer import transfer


def execute_transaction(
    journal, plan, lg, dg, branch, bundle,
    prepare_bundle=None
):
    journal.assert_clear()

    base = plan["destination_head"]
    target = plan["source_head"]

    if plan["action"] == "NOOP":

        if base != target:
            raise ValueError("Invalid NOOP plan")

        return transfer(
            lg, dg, branch, base, target, bundle
        )

    if plan["action"] != "FAST_FORWARD":
        raise ValueError("Unsupported transaction action")

    if base == target:
        raise ValueError("Invalid fast-forward plan")

    journal.begin(
        plan["name"],
        plan["source"],
        plan["destination"],
        base,
        target
    )

    try:
        action = transfer(
            lg, dg, branch, base, target, bundle,
            on_stage=journal.advance,
            prepare_bundle=prepare_bundle
        )

        if action != "FAST_FORWARD":
            raise ValueError("Unexpected transaction result")

        archive = journal.complete()

        print(f"Transaction archived: {archive}")

        return action

    except BaseException as exc:
        if journal.pending() is not None:
            journal.failure(
                f"{type(exc).__name__}: {exc}"
            )
        raise
