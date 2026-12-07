#!/usr/bin/env python3

"""Git bundle transfer and fast-forward transaction engine."""

from pathlib import Path

from sync_conflicts import (
    validate_clean,
    protected_paths,
    incoming_paths,
    validate_conflicts,
)


def require(condition, message):
    if not condition:
        raise ValueError(message)


def revision(git, ref):
    return git("rev-parse", ref).decode("ascii").strip()


def transfer(lg, dg, branch, base, target, bundle,
             on_stage=None, prepare_bundle=None):
    def stage(name):
        if on_stage is not None:
            on_stage(name)

    bundle = Path(bundle)

    tracking = f"refs/remotes/origin/{branch}"
    branch_ref = f"refs/heads/{branch}"

    require(
        revision(lg, branch_ref) == target,
        "Source revision changed"
    )

    require(
        revision(dg, "HEAD") == base,
        "Destination revision changed"
    )

    require(
        revision(dg, tracking) == base,
        "Destination tracking reference changed"
    )

    require(
        lg("symbolic-ref", "HEAD").decode().strip()
        == branch_ref,
        "Source branch changed"
    )

    require(
        dg("symbolic-ref", "HEAD").decode().strip()
        == branch_ref,
        "Destination branch changed"
    )

    validate_clean(lg, "Source")
    validate_clean(dg, "Destination")

    if base == target:
        return "NOOP"

    lg("merge-base", "--is-ancestor", base, target)

    protected = protected_paths(dg)
    incoming = incoming_paths(lg, base, target)

    validate_conflicts(protected, incoming)

    require(
        not bundle.exists() and not bundle.is_symlink(),
        "Transfer bundle already exists"
    )

    print("Creating transfer bundle", flush=True)

    lg(
        "bundle", "create",
        str(bundle),
        branch_ref,
        f"^{base}"
    )

    stage("BUNDLE_CREATED")
    if prepare_bundle is not None:
        prepare_bundle(bundle)

    print("Verifying transfer bundle", flush=True)

    dg("bundle", "verify", str(bundle))

    stage("BUNDLE_VERIFIED")

    print("Importing committed Git objects", flush=True)

    dg("fetch", "--no-tags", str(bundle), branch_ref)

    require(
        revision(dg, "FETCH_HEAD") == target,
        "Imported revision mismatch"
    )

    stage("OBJECTS_IMPORTED")

    # Recheck destination immediately before updating.
    require(
        revision(dg, "HEAD") == base,
        "Destination changed during transfer"
    )

    validate_clean(dg, "Destination")

    require(
        protected_paths(dg) == protected,
        "Protected file inventory changed during transfer"
    )

    validate_conflicts(protected_paths(dg), incoming)

    print("Performing fast-forward update", flush=True)

    dg(
        "merge", "--ff-only",
        "--no-overwrite-ignore",
        target
    )

    stage("FAST_FORWARD_COMPLETE")

    dg("update-ref", tracking, target, base)

    stage("TRACKING_UPDATED")

    print("Verifying final repository state", flush=True)

    require(
        revision(dg, "HEAD") == target,
        "Final HEAD mismatch"
    )

    require(
        revision(dg, tracking) == target,
        "Final tracking reference mismatch"
    )

    validate_clean(dg, "Destination")

    require(
        protected_paths(dg) == protected,
        "Protected file inventory changed"
    )

    stage("VERIFIED")

    return "FAST_FORWARD"
