# preluder
Why not prioritize minimalism of primitive features without compilation and runtime overhead?

## Drop-in use
You can take and drop the headers into your project. what you will get:

- types  -- modern native type aliases without any standart library includes
- typeutils  -- type utility and traits such as is_same<T, U>, is_class<T> and is_lvref<T>
- concepts  -- concepts such as IntConcept, CharConcept and NumericConcept

These namespaces are not automatically included when "preluder/prelude.hpp" gets included:
- bit-types  -- essentially defined via _BitInt() feature
- utils  -- generic utilities such as move and forward
- mem  -- memory related functionality(copyBytes, copyN, construct, destruct) and preluder's allocator system


# License
This project is under [MIT](LICENSE.txt) license.
