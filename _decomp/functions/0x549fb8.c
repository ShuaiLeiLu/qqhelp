// rea decompile_all
// name: FUN_00549fb8
// address: 0x549fb8
// body: available
// range: 0x549fb8-0x54a2c6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00549fb8(void)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int in_stack_00000004;
  int local_c;
  int local_8;
  
  local_8 = 0;
  local_c = 0;
  iVar4 = *(int *)(*(int *)(in_stack_00000004 + -4) + 4);
  cVar1 = FUN_00404544(iVar4,PTR_PTR_0052e690);
  if (cVar1 == '\0') {
    iVar2 = FUN_00404568(iVar4,PTR_PTR_004f7004);
    local_c = 1;
    cVar1 = FUN_00407b88(iVar4 + 0x118,in_stack_00000004 + -0xc);
    if (cVar1 == '\0') {
      cVar1 = (**(code **)(**(int **)(iVar2 + 0x1b0) + 0x48))();
      if (cVar1 != '\0') {
        local_c = 2;
        cVar1 = FUN_00407b88(*(int *)(*(int *)(in_stack_00000004 + -4) + 4) + 0xf0,
                             in_stack_00000004 + -0xc);
        if (cVar1 != '\0') {
          return 2;
        }
      }
      cVar1 = (**(code **)(**(int **)(iVar2 + 0x1b0) + 0x4c))();
      if (cVar1 != '\0') {
        local_c = local_c + 1;
        cVar1 = FUN_00407b88(*(int *)(*(int *)(in_stack_00000004 + -4) + 4) + 200,
                             in_stack_00000004 + -0xc);
        if (cVar1 != '\0') {
          local_8 = local_c;
        }
      }
      if ((local_8 == 0) &&
         (cVar1 = FUN_004fcdf0(*(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 4)), cVar1 != '\0'
         )) {
        cVar1 = FUN_00407b88(*(int *)(*(int *)(in_stack_00000004 + -4) + 4) + 0x140,
                             in_stack_00000004 + -0xc);
        if (cVar1 != '\0') {
          local_8 = local_c + 1;
        }
      }
    }
    else {
      local_8 = local_c;
    }
  }
  else if (*(int *)(iVar4 + 0x26c) != 0) {
    cVar1 = FUN_0053a434(iVar4);
    if ((cVar1 != '\0') && (*(int *)(iVar4 + 0x26c) != 0)) {
      local_c = 1;
      cVar1 = FUN_00407b88(*(int *)(*(int *)(in_stack_00000004 + -4) + 4) + 0x150,
                           in_stack_00000004 + -0xc);
      if (cVar1 == '\0') {
        cVar1 = (**(code **)(**(int **)(iVar4 + 0x26c) + 0x48))();
        if (cVar1 != '\0') {
          local_c = 2;
          cVar1 = FUN_00407b88(*(int *)(*(int *)(in_stack_00000004 + -4) + 4) + 0x128,
                               in_stack_00000004 + -0xc);
          if (cVar1 != '\0') {
            return 2;
          }
        }
        cVar1 = (**(code **)(**(int **)(iVar4 + 0x26c) + 0x4c))();
        if (cVar1 != '\0') {
          local_c = local_c + 1;
          cVar1 = FUN_00407b88(*(int *)(*(int *)(in_stack_00000004 + -4) + 4) + 0x100,
                               in_stack_00000004 + -0xc);
          if (cVar1 != '\0') {
            local_8 = local_c;
          }
        }
        if (local_8 != 0) {
          return local_8;
        }
        if ((*(byte *)(*(int *)(iVar4 + 0x264) + 0x228) & 8) != 0) {
          local_c = local_c + 1;
          cVar1 = FUN_00407b88(*(int *)(*(int *)(in_stack_00000004 + -4) + 4) + 0x178,
                               in_stack_00000004 + -0xc);
          if (cVar1 != '\0') {
            return local_c;
          }
        }
      }
      else {
        local_8 = local_c;
      }
    }
    iVar2 = FUN_00429bc8(*(undefined4 *)(iVar4 + 0x44));
    if (-1 < iVar2 + -1) {
      iVar5 = 0;
      do {
        local_c = local_c + 1;
        iVar3 = FUN_00547c0c(*(undefined4 *)(iVar4 + 0x44),iVar5);
        if (*(char *)(iVar3 + 0x30) != '\0') {
          iVar3 = FUN_00547c0c(*(undefined4 *)(iVar4 + 0x44),iVar5);
          cVar1 = FUN_00407b88(iVar3 + 0x40,in_stack_00000004 + -0xc);
          if (cVar1 != '\0') {
            return local_c;
          }
        }
        iVar5 = iVar5 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    if ((*(int *)(iVar4 + 0xc4) != 0) &&
       (iVar2 = FUN_00429bc8(*(undefined4 *)(*(int *)(iVar4 + 0xc4) + 0x38)), -1 < iVar2 + -1)) {
      iVar5 = 0;
      do {
        local_c = local_c + 1;
        iVar3 = FUN_0052d4a8(*(undefined4 *)(*(int *)(iVar4 + 0xc4) + 0x38),iVar5);
        if (*(char *)(iVar3 + 0x1c) != '\0') {
          iVar3 = FUN_0052d4a8(*(undefined4 *)(*(int *)(iVar4 + 0xc4) + 0x38),iVar5);
          cVar1 = FUN_00407b88(iVar3 + 0xc0,in_stack_00000004 + -0xc);
          if (cVar1 != '\0') {
            iVar4 = FUN_0052d4a8(*(undefined4 *)(*(int *)(iVar4 + 0xc4) + 0x38),iVar5);
            if ((byte)(*(char *)(iVar4 + 0x30) - 3U) < 2) {
              return 0;
            }
            return local_c;
          }
        }
        iVar5 = iVar5 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  return local_8;
}

