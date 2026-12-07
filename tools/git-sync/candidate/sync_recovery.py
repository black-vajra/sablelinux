#!/usr/bin/env python3

"""Read-only interrupted transaction diagnosis."""


def classify_recovery(record, head, tracking):

    base = record["base"]
    target = record["target"]

    if base == target:
        raise ValueError("Invalid transaction revisions")

    if head == base and tracking == base:
        return "REFERENCES_UNCHANGED"

    if head == target and tracking == base:
        return "TRACKING_UPDATE_PENDING"

    if head == target and tracking == target:
        return "FINAL_VERIFICATION_REQUIRED"

    return "UNEXPECTED_REPOSITORY_STATE"


def inspect_recovery(journal, dg, branch):

    record = journal.pending()

    if record is None:
        return {
            "state": "NO_PENDING_TRANSACTION",
            "automatic_recovery": False
        }

    head = dg("rev-parse", "HEAD").decode().strip()

    tracking = dg(
        "rev-parse",
        f"refs/remotes/origin/{branch}"
    ).decode().strip()

    state = classify_recovery(
        record, head, tracking
    )

    return {
        "state": state,
        "repository": record["repository"],
        "transaction_id": record["transaction_id"],
        "recorded_stage": record["stage"],
        "original_revision": record["base"],
        "intended_revision": record["target"],
        "actual_head": head,
        "actual_tracking": tracking,
        "recorded_error": record["error"],
        "automatic_recovery": False,
        "manual_inspection_required": True
    }
