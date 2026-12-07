# Scientific Infrastructure Operating Policy

Established: December 6, 2026

## Radio Astronomy

The HP Pavilion (sable-hp) is the primary collection
and monitoring platform.

An explicit scientific objective is to evaluate the useful
scientific work achievable using older four-core hardware
running SableLinux.

Neither Z890 operating system shall automatically initiate
Radio Astronomy collection or scheduled monitoring.

Radio Astronomy collection on Z890 shall be available
only through explicit operator start and stop commands.

No automatic failover, automatic promotion, or additional
availability monitoring infrastructure is required.

Z890 may maintain verified scientific data replicas and
perform computationally intensive analysis.

These restrictions apply exclusively to Radio Astronomy.
They do not change Rubin/Fink or CISI acquisition objectives.

## Administrative reference

A comprehensive, version-controlled, offline administrative
cheat sheet is a mandatory migration deliverable.

Canonical location:

    docs/administration/CHEATSHEET.md

Include verified operational commands for shared storage,
Git synchronization, scientific projects, Pavilion
administration, networking, backups, BOINC, system health,
and SableLinux development.

Do not present proposed or unimplemented commands as
operational commands.

## Deferred multimedia validation

Ardour, music production, and multimedia environment
validation remain deferred until the current scientific
infrastructure migration objectives are completed.
