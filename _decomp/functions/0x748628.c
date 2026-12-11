// rea decompile_all
// name: FUN_00748628
// address: 0x748628
// body: available
// range: 0x748628-0x7487a3 inclusive
// range: 0x7487bc-0x748c88 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00748628(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  bool bVar5;
  char cVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  int *piVar10;
  int in_stack_00000004;
  
  piVar10 = (int *)(in_stack_00000004 + -4);
  bVar5 = false;
  if (*(int *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) == 0) {
    bVar5 = true;
  }
  else if (((*(int *)(*(int *)(*piVar10 + 0xa4) + 0x14 + *(int *)(in_stack_00000004 + -8) * 0x68) <
             *(int *)(*(int *)(*(int *)(*piVar10 + 0xa4) + 8 +
                              *(int *)(in_stack_00000004 + -8) * 0x68) + 0x18)) &&
           (*(char *)(*(int *)(*(int *)(*piVar10 + 0xa4) + 8 +
                              *(int *)(in_stack_00000004 + -8) * 0x68) + 0x25) != '\0')) ||
          (cVar6 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                                **(undefined4 **)
                                  (*(int *)(*piVar10 + 0xa4) + 8 +
                                  *(int *)(in_stack_00000004 + -8) * 0x68)), cVar6 != '\0')) {
    bVar5 = true;
  }
  else {
    cVar6 = FUN_006fe88c(*piVar10,**(undefined4 **)
                                    (*(int *)(*piVar10 + 0xa4) + 8 +
                                    *(int *)(in_stack_00000004 + -8) * 0x68),0xffffffff);
    if (cVar6 == '\0') {
      iVar7 = *(int *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68);
      if (*(char *)(iVar7 + 0x7d) == '\0') {
        bVar5 = true;
      }
      else if (*(int *)(DAT_0078dc08 + 100) < *(int *)(iVar7 + 0x14)) {
        bVar5 = true;
      }
      else if ((*(char *)(*(int *)(*(int *)(*piVar10 + 0xa4) + 8 +
                                  *(int *)(in_stack_00000004 + -8) * 0x68) + 0x7e) == '\0') ||
              (*PTR_DAT_00787470 != '\0')) {
        if ((*(char *)(*(int *)(*(int *)(*piVar10 + 0xa4) + 8 +
                               *(int *)(in_stack_00000004 + -8) * 0x68) + 0x7f) != '\0') &&
           (cVar6 = FUN_00724158(*piVar10), cVar6 == '\0')) {
          bVar5 = true;
        }
      }
      else {
        bVar5 = true;
      }
    }
  }
  if (bVar5) {
    FUN_0071ea80(*piVar10);
    FUN_0071f188(*piVar10);
    FUN_006ebd88(*(undefined4 *)(in_stack_00000004 + -0xc),
                 *(undefined4 *)(in_stack_00000004 + -0x10));
    switch(*(undefined4 *)(*(int *)(in_stack_00000004 + -0xc) + 0x10)) {
    case 0:
      FUN_0071fb28(*piVar10,*(undefined4 *)
                             (*(int *)(*piVar10 + 0xa4) + 0x14 +
                             *(int *)(in_stack_00000004 + -8) * 0x68));
      iVar7 = FUN_00406858(*(undefined4 *)(*piVar10 + 0x284));
      if (0 < iVar7) {
        iVar9 = *(int *)(in_stack_00000004 + -0x14);
        do {
          piVar1 = (int *)(*(int *)(*piVar10 + 0x284) + *(int *)(in_stack_00000004 + -0x14) * 0xc);
          iVar2 = *piVar1;
          *(int *)(in_stack_00000004 + -0x14) = (*(int *)(in_stack_00000004 + -0x14) + 1) % iVar7;
          if (((*(char *)(iVar2 + 0x25) == '\0') ||
              (*(int *)(iVar2 + 0x18) <=
               *(int *)(*(int *)(*piVar10 + 0xa4) + 0x14 + *(int *)(in_stack_00000004 + -8) * 0x68))
              ) && (0 < piVar1[2])) break;
        } while (iVar9 != *(int *)(in_stack_00000004 + -0x14));
        if ((iVar2 != 0) &&
           (((*(char *)(iVar2 + 0x25) == '\0' ||
             (*(int *)(iVar2 + 0x18) <=
              *(int *)(*(int *)(*piVar10 + 0xa4) + 0x14 + *(int *)(in_stack_00000004 + -8) * 0x68)))
            && (0 < piVar1[2])))) {
          *(int *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) = iVar2;
          piVar1[2] = piVar1[2] - (*(int *)(iVar2 + 0x58) * *(int *)(iVar2 + 0x5c) * 3) / 5;
        }
      }
      iVar7 = *(int *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68);
      iVar9 = *(int *)(*piVar10 + 0xa4);
      if ((((iVar7 == 0) || (iVar9 = in_stack_00000004, *(char *)(iVar7 + 0x7d) == '\0')) ||
          ((*(char *)(*(int *)(*(int *)(*piVar10 + 0xa4) + 8 +
                              *(int *)(in_stack_00000004 + -8) * 0x68) + 0x25) != '\0' &&
           (iVar9 = *(int *)(*piVar10 + 0xa4),
           *(int *)(*(int *)(*piVar10 + 0xa4) + 0x14 + *(int *)(in_stack_00000004 + -8) * 0x68) <
           *(int *)(*(int *)(iVar9 + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) + 0x18))))) ||
         (*(int *)(DAT_0078dc08 + 100) <
          *(int *)(*(int *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68)
                  + 0x14))) {
        uVar8 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,*(undefined4 *)(*piVar10 + 0x294),iVar9
                            );
        *(undefined4 *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
             uVar8;
      }
      break;
    case 1:
      FUN_0071fb28(*piVar10,*(undefined4 *)
                             (*(int *)(*piVar10 + 0xa4) + 0x14 +
                             *(int *)(in_stack_00000004 + -8) * 0x68));
      iVar7 = FUN_00406858(*(undefined4 *)(*piVar10 + 0x28c));
      if (0 < iVar7) {
        iVar9 = *(int *)(in_stack_00000004 + -0x18);
        do {
          iVar2 = *(int *)(*piVar10 + 0x28c) + *(int *)(in_stack_00000004 + -0x18) * 0xc;
          iVar3 = *(int *)(*(int *)(*piVar10 + 0x28c) + *(int *)(in_stack_00000004 + -0x18) * 0xc);
          *(int *)(in_stack_00000004 + -0x18) = (*(int *)(in_stack_00000004 + -0x18) + 1) % iVar7;
          if (((*(char *)(iVar3 + 0x25) == '\0') ||
              (*(int *)(iVar3 + 0x18) <=
               *(int *)(*(int *)(*piVar10 + 0xa4) + 0x14 + *(int *)(in_stack_00000004 + -8) * 0x68))
              ) && (0 < *(int *)(iVar2 + 8))) break;
        } while (iVar9 != *(int *)(in_stack_00000004 + -0x18));
        if ((iVar3 != 0) &&
           (((*(char *)(iVar3 + 0x25) == '\0' ||
             (*(int *)(iVar3 + 0x18) <=
              *(int *)(*(int *)(*piVar10 + 0xa4) + 0x14 + *(int *)(in_stack_00000004 + -8) * 0x68)))
            && (0 < *(int *)(iVar2 + 8))))) {
          *(int *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) = iVar3;
          *(int *)(iVar2 + 8) =
               *(int *)(iVar2 + 8) - (*(int *)(iVar3 + 0x58) * *(int *)(iVar3 + 0x5c) * 3) / 5;
        }
      }
      iVar7 = *(int *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68);
      iVar9 = *(int *)(*piVar10 + 0xa4);
      if (((iVar7 == 0) || (iVar9 = in_stack_00000004, *(char *)(iVar7 + 0x7d) == '\0')) ||
         (((*(char *)(*(int *)(*(int *)(*piVar10 + 0xa4) + 8 +
                              *(int *)(in_stack_00000004 + -8) * 0x68) + 0x25) != '\0' &&
           (iVar9 = *(int *)(*piVar10 + 0xa4),
           *(int *)(*(int *)(*piVar10 + 0xa4) + 0x14 + *(int *)(in_stack_00000004 + -8) * 0x68) <
           *(int *)(*(int *)(iVar9 + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) + 0x18))) ||
          (*(int *)(DAT_0078dc08 + 100) <
           *(int *)(*(int *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68
                            ) + 0x14))))) {
        uVar8 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,*(undefined4 *)(*piVar10 + 0x294),iVar9
                            );
        *(undefined4 *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
             uVar8;
      }
      break;
    case 2:
      uVar8 = FUN_00747ecc(*(undefined4 *)
                            (*(int *)(*piVar10 + 0xa4) + 0x14 +
                            *(int *)(in_stack_00000004 + -8) * 0x68),
                           CONCAT31((int3)((uint)*(int *)(*piVar10 + 0xa4) >> 8),1));
      *(undefined4 *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
           uVar8;
      break;
    case 3:
      uVar8 = FUN_00747ecc(*(undefined4 *)
                            (*(int *)(*piVar10 + 0xa4) + 0x14 +
                            *(int *)(in_stack_00000004 + -8) * 0x68),0);
      *(undefined4 *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
           uVar8;
      break;
    case 4:
      uVar8 = FUN_00748350(*(undefined4 *)
                            (*(int *)(*piVar10 + 0xa4) + 0x14 +
                            *(int *)(in_stack_00000004 + -8) * 0x68));
      *(undefined4 *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
           uVar8;
      break;
    case 5:
      puVar4 = *(undefined4 **)
                (*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68);
      if (puVar4 == (undefined4 *)0x0) {
        uVar8 = FUN_006c278c(*(undefined4 *)PTR_DAT_00787630,
                             *(undefined4 *)(*(int *)(in_stack_00000004 + -0xc) + 0x14));
        *(undefined4 *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
             uVar8;
        cVar6 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,
                             **(undefined4 **)
                               (*(int *)(*piVar10 + 0xa4) + 8 +
                               *(int *)(in_stack_00000004 + -8) * 0x68));
        if (cVar6 != '\0') {
          *(undefined4 *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
               0;
        }
      }
      else {
        cVar6 = FUN_006c2864(*(undefined4 *)PTR_DAT_00787630,*puVar4);
        if (cVar6 != '\0') {
          *(undefined4 *)(*(int *)(*piVar10 + 0xa4) + 8 + *(int *)(in_stack_00000004 + -8) * 0x68) =
               0;
        }
      }
      break;
    default:
      *(undefined4 *)(*(int *)(in_stack_00000004 + -0xc) + 0x10) = 0;
    }
  }
  return;
}

