// rea decompile_all
// name: FUN_00613cac
// address: 0x613cac
// body: available
// range: 0x613cac-0x61404c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x613cc4 (push 0x61404d followed by fs-segment stack chaining); handler 0x61404d lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00613cac(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 local_28;
  undefined4 *local_24;
  undefined4 *local_20;
  int *local_1c;
  undefined4 *local_18;
  int local_14;
  char local_d;
  int local_c;
  undefined4 local_8;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = 0;
  puStack_38 = &LAB_0061404d;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  local_8 = FUN_006139d0(*(undefined4 *)(param_4 + -0x812c),param_2,param_3,param_4);
  do {
    if (local_8 < 0) goto LAB_00614037;
    if (local_8 == *(int *)(param_4 + -0x108)) {
      if (-1 < *(int *)(param_4 + -0x108) + -1) {
        iVar3 = 0;
        local_18 = (undefined4 *)(param_4 + -0xc12c);
        local_1c = (int *)(param_4 + -0x1012c);
        local_14 = *(int *)(param_4 + -0x108);
        do {
          *local_18 = 0;
          *local_1c = iVar3;
          iVar3 = iVar3 + 1;
          local_1c = local_1c + 1;
          local_18 = local_18 + 1;
          local_14 = local_14 + -1;
        } while (local_14 != 0);
      }
      iVar3 = *(int *)(param_4 + -0x108);
      if (iVar3 < 0x1000) {
        local_20 = (undefined4 *)(param_4 + -0xc12c + iVar3 * 4);
        local_24 = (undefined4 *)(param_4 + -0x1012c + iVar3 * 4);
        do {
          *local_20 = 0;
          *local_24 = 0;
          iVar3 = iVar3 + 1;
          local_24 = local_24 + 1;
          local_20 = local_20 + 1;
        } while (iVar3 != 0x1000);
      }
      *(uint *)(param_4 + -0x812c) = *(byte *)(param_4 + -0x1012d) + 1;
      *(int *)(param_4 + -0x10134) = *(int *)(param_4 + -0x108) * 2;
      *(int *)(param_4 + -0x10138) = *(int *)(param_4 + -0x108) + 2;
      *(int *)(param_4 + -0x8128) = param_4 + -0x8124;
      do {
        uVar2 = FUN_006139d0(*(undefined4 *)(param_4 + -0x812c));
        *(undefined4 *)(param_4 + -0x1013c) = uVar2;
        *(undefined4 *)(param_4 + -0x10140) = *(undefined4 *)(param_4 + -0x1013c);
      } while (*(int *)(param_4 + -0x1013c) == *(int *)(param_4 + -0x108));
      local_8 = *(int *)(param_4 + -0x1013c);
      goto LAB_00614037;
    }
    if (local_8 == *(int *)(param_4 + -0x10144)) {
      local_8 = -2;
      if (((*(char *)(param_4 + -0x121) != '\0') ||
          (iVar3 = (**(code **)(**(int **)(param_4 + -0x120) + 0xc))
                             (*(int **)(param_4 + -0x120),&local_d,1), iVar3 != 1)) ||
         (local_d == '\0')) goto LAB_00614037;
      goto LAB_00613e6b;
    }
    iVar3 = local_8;
    if (*(int *)(param_4 + -0x10138) <= local_8) {
      **(undefined4 **)(param_4 + -0x8128) = *(undefined4 *)(param_4 + -0x1013c);
      *(int *)(param_4 + -0x8128) = *(int *)(param_4 + -0x8128) + 4;
      iVar3 = *(int *)(param_4 + -0x10140);
    }
    local_c = local_8;
    if (*(int *)(param_4 + -0x108) <= iVar3) {
      do {
        **(undefined4 **)(param_4 + -0x8128) = *(undefined4 *)(param_4 + -0x1012c + iVar3 * 4);
        *(int *)(param_4 + -0x8128) = *(int *)(param_4 + -0x8128) + 4;
        if (iVar3 == *(int *)(param_4 + -0xc12c + iVar3 * 4)) {
          FUN_004077e0(&PTR_DAT_0060eb38,&local_28);
          FUN_0060edc0(local_28);
        }
        iVar3 = *(int *)(param_4 + -0xc12c + iVar3 * 4);
      } while (*(int *)(param_4 + -0x108) <= iVar3);
    }
    *(undefined4 *)(param_4 + -0x1013c) = *(undefined4 *)(param_4 + -0x1012c + iVar3 * 4);
    **(undefined4 **)(param_4 + -0x8128) = *(undefined4 *)(param_4 + -0x1013c);
    *(int *)(param_4 + -0x8128) = *(int *)(param_4 + -0x8128) + 4;
    local_8 = *(int *)(param_4 + -0x10138);
    if (local_8 < 0x1000) {
      *(undefined4 *)(param_4 + -0xc12c + local_8 * 4) = *(undefined4 *)(param_4 + -0x10140);
      *(undefined4 *)(param_4 + -0x1012c + local_8 * 4) = *(undefined4 *)(param_4 + -0x1013c);
      *(int *)(param_4 + -0x10138) = *(int *)(param_4 + -0x10138) + 1;
      if ((*(int *)(param_4 + -0x10134) <= *(int *)(param_4 + -0x10138)) &&
         (*(int *)(param_4 + -0x10134) < 0x1000)) {
        *(int *)(param_4 + -0x10134) = *(int *)(param_4 + -0x10134) * 2;
        *(int *)(param_4 + -0x812c) = *(int *)(param_4 + -0x812c) + 1;
      }
    }
    *(int *)(param_4 + -0x10140) = local_c;
  } while (*(int *)(param_4 + -0x8128) <= param_4 + -0x8124);
  *(int *)(param_4 + -0x8128) = *(int *)(param_4 + -0x8128) + -4;
  local_8 = **(int **)(param_4 + -0x8128);
  goto LAB_00614037;
  while (local_d != '\0') {
LAB_00613e6b:
    (**(code **)(**(int **)(param_4 + -0x120) + 0x14))(*(int **)(param_4 + -0x120),local_d,1);
    iVar3 = (**(code **)(**(int **)(param_4 + -0x120) + 0xc))
                      (*(int **)(param_4 + -0x120),&local_d,1);
    if (iVar3 != 1) break;
  }
LAB_00614037:
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_00614054;
  puStack_38 = (undefined1 *)0x61404c;
  FUN_004052dc(&local_28,uStack_3c,puVar1);
  return;
}

