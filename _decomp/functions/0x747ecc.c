// rea decompile_all
// name: FUN_00747ecc
// address: 0x747ecc
// body: available
// range: 0x747ecc-0x74807f inclusive
// range: 0x7481d7-0x74833a inclusive
// range: 0x748345-0x74834e inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x747ef1 (push 0x74833b followed by fs-segment stack chaining); handler 0x74833b lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00747ecc(int param_1,byte param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  undefined *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c;
  undefined4 uStack_28;
  undefined4 local_24;
  undefined4 uStack_20;
  undefined4 local_1c;
  undefined4 uStack_18;
  int local_10;
  undefined1 auStack_c [8];
  
  puVar2 = PTR_DAT_00787630;
  puStack_3c = auStack_c + 8;
  local_10 = 0;
  puStack_40 = &LAB_0074833b;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  local_1c = 0;
  uStack_18 = 0;
  iVar4 = FUN_00406858(*(undefined4 *)(*(int *)puVar2 + 4));
  if (-1 < iVar4 + -1) {
    iVar5 = 0;
    do {
      if ((((*(char *)(*(int *)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4) + 0x7e) == '\0') ||
           (*PTR_DAT_00787470 != '\0')) &&
          ((*(char *)(*(int *)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4) + 0x7f) == '\0' ||
           (cVar3 = FUN_00724158(*(undefined4 *)(param_4 + -4)), cVar3 != '\0')))) &&
         ((((*PTR_DAT_0078685c == '\0' ||
            (*(char *)(*(int *)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4) + 0x80) == '\0')) &&
           (*(byte *)(*(int *)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4) + 0x154) != (param_2 ^ 1)))
          && (cVar3 = FUN_006c2864(*(undefined4 *)puVar2,
                                   **(undefined4 **)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4)),
             cVar3 == '\0')))) {
        iVar1 = *(int *)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4);
        if (*(char *)(iVar1 + 0x25) == '\0') {
          cVar3 = FUN_006fe88c(*(undefined4 *)(param_4 + -4),
                               **(undefined4 **)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4),
                               0xffffffff);
          if ((cVar3 == '\0') ||
             (*(double *)(*(int *)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4) + 0x90) <
              (double)CONCAT44(uStack_18,local_1c))) {
            iVar1 = *(int *)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4);
            if ((*(char *)(iVar1 + 0x7d) != '\0') &&
               (((double)CONCAT44(uStack_18,local_1c) <= *(double *)(iVar1 + 0x88) &&
                (*(int *)(iVar1 + 0x14) <= *(int *)(DAT_0078dc08 + 100))))) {
              local_1c = *(undefined4 *)(iVar1 + 0x88);
              uStack_18 = *(undefined4 *)(iVar1 + 0x8c);
              local_10 = iVar1;
            }
          }
          else {
            local_10 = *(int *)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4);
            local_1c = *(undefined4 *)(local_10 + 0x90);
            uStack_18 = *(undefined4 *)(local_10 + 0x94);
          }
        }
        else if (*(int *)(iVar1 + 0x18) < param_1) {
          switch(param_1) {
          case 0:
            local_2c = *(undefined4 *)(iVar1 + 0x90);
            uStack_28 = *(undefined4 *)(iVar1 + 0x94);
            local_24 = *(undefined4 *)(iVar1 + 0x88);
            uStack_20 = *(undefined4 *)(iVar1 + 0x8c);
            break;
          case 1:
            local_2c = *(undefined4 *)(iVar1 + 0xa8);
            uStack_28 = *(undefined4 *)(iVar1 + 0xac);
            local_24 = *(undefined4 *)(iVar1 + 0xa0);
            uStack_20 = *(undefined4 *)(iVar1 + 0xa4);
            break;
          case 2:
            local_2c = *(undefined4 *)(iVar1 + 0xc0);
            uStack_28 = *(undefined4 *)(iVar1 + 0xc4);
            local_24 = *(undefined4 *)(iVar1 + 0xb8);
            uStack_20 = *(undefined4 *)(iVar1 + 0xbc);
            break;
          default:
            local_2c = *(undefined4 *)(iVar1 + 0x90);
            uStack_28 = *(undefined4 *)(iVar1 + 0x94);
            local_24 = *(undefined4 *)(iVar1 + 0x88);
            uStack_20 = *(undefined4 *)(iVar1 + 0x8c);
            break;
          case 4:
            local_2c = *(undefined4 *)(iVar1 + 0xd8);
            uStack_28 = *(undefined4 *)(iVar1 + 0xdc);
            local_24 = *(undefined4 *)(iVar1 + 0xd0);
            uStack_20 = *(undefined4 *)(iVar1 + 0xd4);
            break;
          case 8:
            local_2c = *(undefined4 *)(iVar1 + 0xf0);
            uStack_28 = *(undefined4 *)(iVar1 + 0xf4);
            local_24 = *(undefined4 *)(iVar1 + 0xe8);
            uStack_20 = *(undefined4 *)(iVar1 + 0xec);
            break;
          case 0x10:
            local_2c = *(undefined4 *)(iVar1 + 0x108);
            uStack_28 = *(undefined4 *)(iVar1 + 0x10c);
            local_24 = *(undefined4 *)(iVar1 + 0x100);
            uStack_20 = *(undefined4 *)(iVar1 + 0x104);
            break;
          case 0x20:
            local_2c = *(undefined4 *)(iVar1 + 0x120);
            uStack_28 = *(undefined4 *)(iVar1 + 0x124);
            local_24 = *(undefined4 *)(iVar1 + 0x118);
            uStack_20 = *(undefined4 *)(iVar1 + 0x11c);
          }
          cVar3 = FUN_006fe88c(*(undefined4 *)(param_4 + -4),
                               **(undefined4 **)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4),
                               0xffffffff);
          if ((cVar3 == '\0') ||
             ((double)CONCAT44(uStack_28,local_2c) < (double)CONCAT44(uStack_18,local_1c))) {
            iVar1 = *(int *)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4);
            if ((*(char *)(iVar1 + 0x7d) != '\0') &&
               (((double)CONCAT44(uStack_18,local_1c) <= (double)CONCAT44(uStack_20,local_24) &&
                (*(int *)(iVar1 + 0x14) <= *(int *)(DAT_0078dc08 + 100))))) {
              local_1c = local_24;
              uStack_18 = uStack_20;
              local_10 = iVar1;
            }
          }
          else {
            local_1c = local_2c;
            uStack_18 = uStack_28;
            local_10 = *(int *)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4);
          }
        }
        else if (*(int *)(*(int *)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4) + 0x18) == param_1) {
          cVar3 = FUN_006fe88c(*(undefined4 *)(param_4 + -4),
                               **(undefined4 **)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4),
                               0xffffffff);
          if ((cVar3 == '\0') ||
             (*(double *)(*(int *)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4) + 0x90) <
              (double)CONCAT44(uStack_18,local_1c))) {
            iVar1 = *(int *)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4);
            if ((*(char *)(iVar1 + 0x7d) != '\0') &&
               (((double)CONCAT44(uStack_18,local_1c) <= *(double *)(iVar1 + 0x88) &&
                (*(int *)(iVar1 + 0x14) <= *(int *)(DAT_0078dc08 + 100))))) {
              local_1c = *(undefined4 *)(iVar1 + 0x88);
              uStack_18 = *(undefined4 *)(iVar1 + 0x8c);
              local_10 = iVar1;
            }
          }
          else {
            local_10 = *(int *)(*(int *)(*(int *)puVar2 + 4) + iVar5 * 4);
            local_1c = *(undefined4 *)(local_10 + 0x90);
            uStack_18 = *(undefined4 *)(local_10 + 0x94);
          }
        }
      }
      iVar5 = iVar5 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  *in_FS_OFFSET = uStack_44;
  return local_10;
}

