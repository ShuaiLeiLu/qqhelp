// rea decompile_all
// name: FUN_005e5f38
// address: 0x5e5f38
// body: available
// range: 0x5e5f38-0x5e6212 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005e5f38(int param_1,int param_2,undefined4 param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined2 local_1c;
  undefined2 local_1a;
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_14;
  undefined2 local_12;
  int local_10;
  int local_c;
  undefined2 local_6;
  
  if (param_1 != 0) {
    iVar2 = 0;
    iVar3 = 0;
    local_10 = param_2;
    local_c = param_1;
    if (0 < param_2) {
      do {
        local_6 = *(ushort *)(local_c + iVar2 * 2);
        uVar1 = (uint)local_6;
        if (uVar1 < 0x23) {
          if ((uVar1 == 0x22) || ((uVar1 - 8 < 3 || (uVar1 - 0xc < 2)))) goto LAB_005e5f97;
LAB_005e60b3:
          if (local_6 < 0x100) {
            if ((local_6 < 0x20) || (0x7f < local_6)) {
              if (0 < iVar2 - iVar3) {
                (**(code **)**(undefined4 **)(param_4 + -4))
                          (*(undefined4 **)(param_4 + -4),iVar3 * 2 + local_c,iVar2 - iVar3);
              }
              local_1c = 0x5c;
              local_1a = 0x75;
              local_18 = 0x30;
              local_16 = 0x30;
              local_14 = *(undefined2 *)(PTR_u_0123456789abcdef_00782918 + (uint)(local_6 >> 4) * 2)
              ;
              local_12 = *(undefined2 *)
                          (PTR_u_0123456789abcdef_00782918 + (uint)(local_6 & 0xf) * 2);
              (**(code **)**(undefined4 **)(param_4 + -4))
                        (*(undefined4 **)(param_4 + -4),&local_1c,6);
              iVar3 = iVar2 + 1;
            }
          }
          else {
            if (0 < iVar2 - iVar3) {
              (**(code **)**(undefined4 **)(param_4 + -4))
                        (*(undefined4 **)(param_4 + -4),iVar3 * 2 + local_c,iVar2 - iVar3);
            }
            local_1c = 0x5c;
            local_1a = 0x75;
            local_18 = *(undefined2 *)
                        (PTR_u_0123456789abcdef_00782918 + (uint)(local_6._1_1_ >> 4) * 2);
            local_16 = *(undefined2 *)
                        (PTR_u_0123456789abcdef_00782918 + (uint)(local_6._1_1_ & 0xf) * 2);
            local_14 = *(undefined2 *)
                        (PTR_u_0123456789abcdef_00782918 + (uint)((byte)local_6 >> 4) * 2);
            local_12 = *(undefined2 *)
                        (PTR_u_0123456789abcdef_00782918 + (uint)((byte)local_6 & 0xf) * 2);
            (**(code **)**(undefined4 **)(param_4 + -4))(*(undefined4 **)(param_4 + -4),&local_1c,6)
            ;
            iVar3 = iVar2 + 1;
          }
        }
        else {
          if ((uVar1 != 0x2f) && (uVar1 != 0x5c)) goto LAB_005e60b3;
LAB_005e5f97:
          if (0 < iVar2 - iVar3) {
            (**(code **)**(undefined4 **)(param_4 + -4))
                      (*(undefined4 **)(param_4 + -4),iVar3 * 2 + local_c,iVar2 - iVar3);
          }
          if (local_6 == 8) {
            (**(code **)**(undefined4 **)(param_4 + -4))
                      (*(undefined4 **)(param_4 + -4),PTR_DAT_0078291c,2);
          }
          else if (local_6 == 9) {
            (**(code **)**(undefined4 **)(param_4 + -4))
                      (*(undefined4 **)(param_4 + -4),PTR_PTR_00782928,2);
          }
          else if (local_6 == 10) {
            (**(code **)**(undefined4 **)(param_4 + -4))
                      (*(undefined4 **)(param_4 + -4),PTR_PTR_00782920,2);
          }
          else if (local_6 == 0xc) {
            (**(code **)**(undefined4 **)(param_4 + -4))
                      (*(undefined4 **)(param_4 + -4),PTR_DAT_0078292c,2);
          }
          else if (local_6 == 0xd) {
            (**(code **)**(undefined4 **)(param_4 + -4))
                      (*(undefined4 **)(param_4 + -4),PTR_PTR_00782924,2);
          }
          else if (local_6 == 0x22) {
            (**(code **)**(undefined4 **)(param_4 + -4))
                      (*(undefined4 **)(param_4 + -4),PTR_DAT_00782930,2);
          }
          else if (local_6 == 0x5c) {
            (**(code **)**(undefined4 **)(param_4 + -4))
                      (*(undefined4 **)(param_4 + -4),PTR_DAT_00782934,2);
          }
          else if (local_6 == 0x2f) {
            (**(code **)**(undefined4 **)(param_4 + -4))
                      (*(undefined4 **)(param_4 + -4),PTR_DAT_00782938,2);
          }
          iVar3 = iVar2 + 1;
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < local_10);
    }
    if (0 < iVar2 - iVar3) {
      (**(code **)**(undefined4 **)(param_4 + -4))
                (*(undefined4 **)(param_4 + -4),iVar3 * 2 + local_c,iVar2 - iVar3);
    }
  }
  return 0;
}

