// rea decompile_all
// name: FUN_00748350
// address: 0x748350
// body: available
// range: 0x748350-0x7484d1 inclusive
// range: 0x7485a2-0x748613 inclusive
// range: 0x74861e-0x748627 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x748372 (push 0x748614 followed by fs-segment stack chaining); handler 0x748614 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00748350(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  char cVar4;
  char cVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  int local_20;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 local_14;
  undefined4 uStack_10;
  int local_c;
  undefined1 local_8 [4];
  
  puVar3 = PTR_DAT_00787630;
  puStack_30 = local_8 + 4;
  local_c = 0;
  puStack_34 = &LAB_00748614;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  local_14 = 0;
  uStack_10 = 0;
  local_20 = FUN_00406858(*(undefined4 *)(*(int *)puVar3 + 4));
  if (-1 < local_20 + -1) {
    iVar6 = 0;
    do {
      if ((((*(char *)(*(int *)(*(int *)(*(int *)puVar3 + 4) + iVar6 * 4) + 0x7e) == '\0') ||
           (*PTR_DAT_00787470 != '\0')) &&
          ((*(char *)(*(int *)(*(int *)(*(int *)puVar3 + 4) + iVar6 * 4) + 0x7f) == '\0' ||
           (cVar4 = FUN_00724158(*(undefined4 *)(param_4 + -4)), cVar4 != '\0')))) &&
         (((((*PTR_DAT_0078685c == '\0' ||
             (*(char *)(*(int *)(*(int *)(*(int *)puVar3 + 4) + iVar6 * 4) + 0x80) == '\0')) &&
            (cVar4 = FUN_006fe88c(*(undefined4 *)(param_4 + -4),
                                  **(undefined4 **)(*(int *)(*(int *)puVar3 + 4) + iVar6 * 4),
                                  0xffffffff),
            *(char *)(*(int *)(*(int *)(*(int *)puVar3 + 4) + iVar6 * 4) + 0x7d) != '\0' ||
            cVar4 != '\0')) &&
           ((cVar5 = FUN_006c2864(*(undefined4 *)puVar3,
                                  **(undefined4 **)(*(int *)(*(int *)puVar3 + 4) + iVar6 * 4)),
            cVar5 == '\0' &&
            (cVar4 != '\0' ||
             *(int *)(*(int *)(*(int *)(*(int *)puVar3 + 4) + iVar6 * 4) + 0x14) <=
             *(int *)(DAT_0078dc08 + 100))))) &&
          (*(int *)(*(int *)(*(int *)(*(int *)puVar3 + 4) + iVar6 * 4) + 0x18) <= param_1)))) {
        iVar1 = *(int *)(*(int *)(*(int *)puVar3 + 4) + iVar6 * 4);
        if (*(char *)(iVar1 + 0x25) == '\0') {
          if ((double)CONCAT44(uStack_10,local_14) <= *(double *)(iVar1 + 0x98)) {
            iVar2 = *(int *)(*(int *)(*(int *)puVar3 + 4) + iVar6 * 4);
            local_14 = *(undefined4 *)(iVar2 + 0x98);
            uStack_10 = *(undefined4 *)(iVar2 + 0x9c);
            local_c = iVar1;
          }
        }
        else if (*(int *)(iVar1 + 0x18) < param_1) {
          switch(param_1) {
          case 0:
            local_1c = *(undefined4 *)(iVar1 + 0x98);
            uStack_18 = *(undefined4 *)(iVar1 + 0x9c);
            break;
          case 1:
            local_1c = *(undefined4 *)(iVar1 + 0xb0);
            uStack_18 = *(undefined4 *)(iVar1 + 0xb4);
            break;
          case 2:
            local_1c = *(undefined4 *)(iVar1 + 200);
            uStack_18 = *(undefined4 *)(iVar1 + 0xcc);
            break;
          default:
            local_1c = *(undefined4 *)(iVar1 + 0x98);
            uStack_18 = *(undefined4 *)(iVar1 + 0x9c);
            break;
          case 4:
            local_1c = *(undefined4 *)(iVar1 + 0xe0);
            uStack_18 = *(undefined4 *)(iVar1 + 0xe4);
            break;
          case 8:
            local_1c = *(undefined4 *)(iVar1 + 0xf8);
            uStack_18 = *(undefined4 *)(iVar1 + 0xfc);
            break;
          case 0x10:
            local_1c = *(undefined4 *)(iVar1 + 0x110);
            uStack_18 = *(undefined4 *)(iVar1 + 0x114);
            break;
          case 0x20:
            local_1c = *(undefined4 *)(iVar1 + 0x128);
            uStack_18 = *(undefined4 *)(iVar1 + 300);
          }
          if ((double)CONCAT44(uStack_10,local_14) <= (double)CONCAT44(uStack_18,local_1c)) {
            local_14 = local_1c;
            uStack_10 = uStack_18;
            local_c = iVar1;
          }
        }
        else if ((*(int *)(iVar1 + 0x18) == param_1) &&
                ((double)CONCAT44(uStack_10,local_14) <= *(double *)(iVar1 + 0x98))) {
          iVar2 = *(int *)(*(int *)(*(int *)puVar3 + 4) + iVar6 * 4);
          local_14 = *(undefined4 *)(iVar2 + 0x98);
          uStack_10 = *(undefined4 *)(iVar2 + 0x9c);
          local_c = iVar1;
        }
      }
      iVar6 = iVar6 + 1;
      local_20 = local_20 + -1;
    } while (local_20 != 0);
  }
  *in_FS_OFFSET = uStack_38;
  return local_c;
}

