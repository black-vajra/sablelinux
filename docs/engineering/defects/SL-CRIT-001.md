# SL-CRIT-001 — Incorrect deployed root filesystem permissions

Severity: CRITICAL

Classification: Build/deployment integrity and security

Status: OPEN — running installation corrected;
root cause and pipeline remediation outstanding.

Release blocker: YES

Discovered: December 6, 2026

Platform: Z890 canonical SableLinux installation

## Observed defect

The deployed root filesystem directory had:

    Ownership: UID 0, GID 1000
    Permissions: 2775
    Symbolic mode: drwxrwsr-x

GID 1000 had no corresponding entry in the running
SableLinux group database.

The root directory was group-writable and carried the
setgid bit.

This condition was discovered during installation-path
trust validation for sable-git-sync v0.2.0.

The affected installation was deployed alongside the
most recent local kernel build.

The precise point at which the incorrect ownership and
permissions were introduced has not been established.

## Security implications

A group-writable root directory can permit processes
holding the corresponding numeric GID to modify
top-level directory entries, subject to other applicable
filesystem and security restrictions.

The setgid bit can propagate unintended group ownership
to newly created filesystem objects.

No exploitation has been established.

## Initial correction attempt

    sudo chown 0:0 /
    sudo chmod 0755 /

Observed resulting permissions:

    Ownership: 0:0
    Permissions: 2755

The setgid bit remained present.

Explicit removal was therefore required:

    sudo chmod g-s /

Final required and verified state:

    Ownership: 0:0
    Permissions: 0755

## Root cause investigation

Investigate:

- Canonical rootfs generation.
- Staging directory creation and permissions.
- Archive extraction and filesystem copying.
- SquashFS root inode metadata.
- Live root and overlay initialization.
- Installer filesystem deployment.
- Ownership and permission preservation.
- Filesystem image generation.
- Existing root directory metadata on secondary installs.

Do not assume kernel compilation caused this defect.

## Mandatory release acceptance criteria

The root filesystem directory must have:

    UID: 0
    GID: 0
    Mode: 0755

Validate at the following boundaries:

1. Canonical staging root.
2. Generated SquashFS root inode.
3. Booted live filesystem.
4. Installer deployment target.
5. First boot of installed system.
6. Physical hardware release validation.

Validation failures must terminate the corresponding
build, deployment, or release validation operation.

Reference assertion for an accessible filesystem root:

    test "$(stat -c '%a:%u:%g' "$ROOT")" = "755:0:0"

## Closure requirements

- Establish the actual root cause.
- Correct the responsible generation or deployment script.
- Implement automated permission assertions.
- Validate existing SableLinux installations.
- Rebuild affected artifacts from canonical inputs.
- Demonstrate successful QEMU and installation validation.
- Record corrective commits and validation evidence.

A local permission correction alone does not close
this defect.

## Running system correction evidence

```text
Mon Dec  7 03:09:34 AM UTC 2026
Linux SableLinux 6.16.1-sable-portable-test1 #1 SMP PREEMPT_DYNAMIC Mon Nov 16 13:30:58 EST 2026 x86_64 GNU/Linux
drwxr-xr-x 755 0:0 /
# file: /
# owner: root
# group: root
user::rwx
group::r-x
other::r-x

```
