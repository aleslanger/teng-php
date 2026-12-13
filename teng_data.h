/*
 * Teng PHP extension -- data tree handling.
 *
 * Copyright (c) 2026 Aleš Langer
 *
 * Licensed under the PHP License, version 4 (Modified BSD License),
 * see the LICENSE file.
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef TENG_DATA_H
#define TENG_DATA_H

extern "C" {
#include "php.h"
}

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <teng/fragment.h>

namespace tengphp {

/** Data tree shared by the root TengFragment and every handle derived from
 *  it. Releasing the root frees the tree and invalidates all handles. */
class DataTree {
public:
    DataTree() : root_(std::make_unique<Teng::Fragment_t>()) {}

    bool isReleased() const { return !root_; }
    void release() { root_.reset(); }
    Teng::Fragment_t *root() { return root_.get(); }

private:
    std::unique_ptr<Teng::Fragment_t> root_;
};

/** One step from a fragment to a nested fragment: list name and position. */
struct PathStep {
    std::string name;
    std::size_t index;
};

/** Handle of a fragment inside a data tree.
 *
 *  libteng 5 stores sibling fragments by value in a std::vector, so a raw
 *  Fragment_t pointer dangles as soon as another sibling is added. The handle
 *  therefore stores the path from the root and resolves it on every use. */
class FragmentHandle {
public:
    static FragmentHandle makeRoot() {
        return FragmentHandle(std::make_shared<DataTree>(), {});
    }

    bool isRoot() const { return path_.empty(); }
    bool isReleased() const { return !tree_ || tree_->isReleased(); }
    void releaseTree() { tree_->release(); }

    /** Resolve the fragment; nullptr when the tree has been released. */
    Teng::Fragment_t *resolve() const;

    /** Append @p content as a fragment named @p name under this one; the
     *  returned handle shares the tree. Empty when the tree is released. */
    std::optional<FragmentHandle> addChild(const std::string &name,
                                           Teng::Fragment_t &&content) const;

private:
    FragmentHandle(std::shared_ptr<DataTree> tree, std::vector<PathStep> path)
        : tree_(std::move(tree)), path_(std::move(path)) {}

    std::shared_ptr<DataTree> tree_;
    std::vector<PathStep> path_;
};

/** Fill @p fragment from a PHP array: string keys with scalar values become
 *  variables (stringified), string keys with array values become lists of
 *  nested fragments. Emits PHP warnings/notices like the PHP 5 extension.
 *  @return false on failure (a warning was emitted or an exception thrown) */
bool populateFragment(Teng::Fragment_t &fragment, HashTable *data);

} // namespace tengphp

#endif // TENG_DATA_H
