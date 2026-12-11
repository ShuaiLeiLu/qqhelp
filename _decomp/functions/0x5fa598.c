// rea decompile_all
// name: FUN_005fa598
// address: 0x5fa598
// body: available
// range: 0x5fa598-0x5fa63d inclusive
// range: 0x5fa65e-0x5fa681 inclusive
// range: 0x5fa6ba-0x5fa6e6 inclusive
// range: 0x5fa6fb-0x5fa72d inclusive
// range: 0x5fa767-0x5fa783 inclusive
// range: 0x5fa7dd-0x5fa8a1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_005fa598(int *param_1)

{
  int iVar1;
  
  do {
    if (param_1[0x68] == 0) {
      if (*(int *)(param_1[0x6e] + 0xc) == 0) {
        iVar1 = FUN_005fa4fc(param_1);
        if (iVar1 == 0) {
          return 0;
        }
      }
      else {
        iVar1 = FUN_005fa3e8(param_1);
        if (iVar1 == 0) {
          return 0;
        }
      }
    }
    iVar1 = param_1[0x68];
    if (iVar1 < 0xcd) {
      if (iVar1 < 0xc5) {
        if (iVar1 < 0xc3) {
          if (iVar1 == 0xc2) {
            iVar1 = FUN_005f8e24(param_1,1,0);
            if (iVar1 == 0) {
              return 0;
            }
          }
          else {
            if (iVar1 == 1) goto LAB_005fa84d;
            if (1 < iVar1 - 0xc0U) goto LAB_005fa87d;
            iVar1 = FUN_005f8e24(param_1,0,0);
            if (iVar1 == 0) {
              return 0;
            }
          }
        }
        else {
          if (iVar1 == 0xc3) goto LAB_005fa767;
          if (iVar1 != 0xc4) goto LAB_005fa87d;
          iVar1 = FUN_005f94e4(param_1);
          if (iVar1 == 0) {
            return 0;
          }
        }
      }
      else {
        switch(iVar1) {
        case 0xc5:
        case 0xc6:
        case 199:
        case 200:
        case 0xcb:
LAB_005fa767:
          iVar1 = *param_1;
          *(undefined4 *)(iVar1 + 0x14) = 0x3c;
          *(int *)(iVar1 + 0x18) = param_1[0x68];
          (**(code **)*param_1)();
          break;
        case 0xc9:
          iVar1 = FUN_005f8e24(param_1,0,1);
          if (iVar1 == 0) {
            return 0;
          }
          break;
        case 0xca:
          iVar1 = FUN_005f8e24(param_1,1,1);
          if (iVar1 == 0) {
            return 0;
          }
          break;
        case 0xcc:
          iVar1 = FUN_005fa34c(param_1);
          if (iVar1 == 0) {
            return 0;
          }
          break;
        default:
LAB_005fa87d:
          iVar1 = *param_1;
          *(undefined4 *)(iVar1 + 0x14) = 0x44;
          *(int *)(iVar1 + 0x18) = param_1[0x68];
          (**(code **)*param_1)();
        }
      }
    }
    else if (iVar1 < 0xdc) {
      if (iVar1 == 0xdb) {
        iVar1 = FUN_005f9818(param_1);
        if (iVar1 == 0) {
          return 0;
        }
      }
      else {
        switch(iVar1) {
        case 0xcd:
        case 0xce:
        case 0xcf:
          goto LAB_005fa767;
        case 0xd0:
        case 0xd1:
        case 0xd2:
        case 0xd3:
        case 0xd4:
        case 0xd5:
        case 0xd6:
        case 0xd7:
LAB_005fa84d:
          iVar1 = *param_1;
          *(undefined4 *)(iVar1 + 0x14) = 0x5c;
          *(int *)(iVar1 + 0x18) = param_1[0x68];
          (**(code **)(*param_1 + 4))(param_1,1);
          break;
        case 0xd8:
          iVar1 = func_0x005f8d70(param_1);
          if (iVar1 == 0) {
            return 0;
          }
          break;
        case 0xd9:
          *(undefined4 *)(*param_1 + 0x14) = 0x55;
          (**(code **)(*param_1 + 4))(param_1,1);
          param_1[0x68] = 0;
          return 2;
        case 0xda:
          iVar1 = FUN_005f91a4(param_1);
          if (iVar1 == 0) {
            return 0;
          }
          param_1[0x68] = 0;
          return 1;
        default:
          goto LAB_005fa87d;
        }
      }
    }
    else if (iVar1 == 0xdc) {
      iVar1 = FUN_005fa34c(param_1);
      if (iVar1 == 0) {
        return 0;
      }
    }
    else if (iVar1 == 0xdd) {
      iVar1 = FUN_005f9ab4(param_1);
      if (iVar1 == 0) {
        return 0;
      }
    }
    else if (iVar1 - 0xe0U < 0x10) {
      iVar1 = (**(code **)(param_1[0x6e] + -0x360 + param_1[0x68] * 4))(param_1);
      if (iVar1 == 0) {
        return 0;
      }
    }
    else {
      if (iVar1 != 0xfe) goto LAB_005fa87d;
      iVar1 = (**(code **)(param_1[0x6e] + 0x1c))();
      if (iVar1 == 0) {
        return 0;
      }
    }
    param_1[0x68] = 0;
  } while( true );
}

